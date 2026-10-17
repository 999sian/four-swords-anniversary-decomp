#!/usr/bin/env python3
"""Exercise TSV body bounds, real header-bearing TUs, names, and a wrong ARM call opcode."""
import contextlib
import io
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

import verify_strict as strict


def check_row(ledger, address, corrupt_call=False):
    row = next(line for line in (strict.ROOT / ledger).read_text().splitlines()
               if line.split("\t", 1)[0] == address)
    real_rom_func = strict.cm.rom_func

    def rom_func(addr, size=None, mod="arm9"):
        body, thumb = real_rom_func(addr, size, mod)
        if corrupt_call and addr == int(address, 16):
            body = bytearray(body)
            # The original heap allocator calls at +0x4c. BL -> B changes the
            # unmasked opcode, not its linker-managed branch displacement.
            assert body[0x4f] == 0xeb
            body[0x4f] = 0xea
            body = bytes(body)
        return body, thumb

    with tempfile.TemporaryDirectory(prefix="strict-check-") as tmp:
        ledger_path = Path(tmp) / "claim.tsv"
        ledger_path.write_text(row + "\n")
        output = io.StringIO()
        with patch.object(sys, "argv", ["verify_strict.py", str(ledger_path), "--expect", "1"]), \
                patch.object(strict.cm, "rom_func", rom_func), contextlib.redirect_stdout(output):
            result = strict.main()
        return result, output.getvalue()


def check_size_bounds():
    vm = strict.vm
    addr = 0x020904b0
    canonical, _ = strict.cm.rom_func(addr)
    assert len(canonical) == 48
    with tempfile.TemporaryDirectory(prefix="size-check-") as tmp:
        ledger = Path(tmp) / "claim.tsv"
        for text, size in (("48", 48), ("048", 48), ("0x30", 48), ("0X30", 48),
                           (" 48 ", 48), ("010", 10)):
            ledger.write_text(f"{addr:#x}\tSndVoice::SndVoice\t{text}\tarm\tMATCH\t"
                              "src/data/s6_SoundChannel.cpp\tctor\n")
            row, = vm.collect_rows([ledger])
            resolved = vm.resolve(row, {})
            assert resolved == (addr, size, False), (text, resolved)
            strict_row, = strict.load_rows(ledger)
            for start, bound in ((resolved[0], resolved[1]),
                                 (strict_row["addr"], strict_row["size"])):
                body, _ = strict.cm.rom_func(start, bound)
                assert body == canonical[:size] and len(body) == size, text
        for text in ("", "0x", "0xZZ", "48.0", "forty-eight", "0b110000", "0o60"):
            ledger.write_text(f"{addr:#x}\tSndVoice::SndVoice\t{text}\tarm\tMATCH\t"
                              "src/data/s6_SoundChannel.cpp\tctor\n")
            row, = vm.collect_rows([ledger])
            for load in (lambda: vm.resolve(row, {}), lambda: strict.load_rows(ledger)):
                try:
                    load()
                except ValueError:
                    pass
                else:
                    raise AssertionError(f"malformed size accepted: {text!r}")


def check_exact_elf_symbol():
    cm = strict.cm
    cm.ensure_ccbin()
    with tempfile.TemporaryDirectory(prefix="elf-symbol-check-") as tmp:
        source = Path(tmp) / "symbols.c"
        obj = Path(tmp) / "symbols.o"
        source.write_text("int target_extra(void) { return 1; }\n"
                          "int target(void) { return 2; }\n")
        ok, message = cm.compile_obj(strict.vm.VERSION, source, cm.DEFAULT_FLAGS, obj, tmp)
        assert ok, message
        exact = strict.obj_funcs_with_relocs(obj)
        body, _, name = cm.elf_func(obj, "target")
        assert name == "target" and body == exact["target"][0], name
        body, _, name = cm.elf_func(obj, "target_ext")
        assert name == "target_extra" and body == exact["target_extra"][0], name


def check_qualified_names():
    cm = strict.cm
    with tempfile.TemporaryDirectory(prefix="qualified-check-") as tmp:
        source = Path(tmp) / "qualified.cpp"
        obj = Path(tmp) / "qualified.o"
        source.write_text("namespace ns { struct C { int f() const; int fx(); }; int g(int); }\n"
                          "namespace o { namespace ns { int g(int a) { return a + 3; } } }\n"
                          "int ns::C::f() const { return 1; }\n"
                          "int ns::C::fx() { return 2; }\n"
                          "int ns::g(int a) { return a + 1; }\n")
        ok, message = cm.compile_obj(strict.vm.VERSION, source, cm.DEFAULT_FLAGS + " -lang c++",
                                     obj, tmp)
        assert ok, message
        got = strict.obj_funcs_with_relocs(obj)
        for name, expect in (("ns::C::f", "_ZNK2ns1C1fEv"), ("ns::C::fx", "_ZN2ns1C2fxEv"),
                             ("ns::g", "_ZN2ns1gEi")):
            assert strict.find_symbols(got, name) == [expect], (name, sorted(got))
        assert strict.find_symbols(got, "C::f") == []
        assert strict.find_symbols(got, "g") == []


if __name__ == "__main__":
    check_exact_elf_symbol()
    check_qualified_names()
    check_size_bounds()
    result, output = check_row("docs/decomp/r7_020c.tsv", "0x020c2784")
    assert result == 0, output
    result, output = check_row("docs/decomp/w3_b20c0_snd.tsv", "0x020c1014")
    assert result == 0, output
    result, output = check_row("docs/decomp/r7_020c.tsv", "0x020c2784", corrupt_call=True)
    assert result == 1 and "strict 1 managed 1 -- code differs" in output, output
    # Ledger name Chime_ClampY is a doc name; the source function is func_02076150.
    assert strict.rom_directive_names(strict.ROOT / "src/regions/s11_c6.cpp")[0x02076150] \
        == [["Chime_ClampY", "func_02076150"]]
    with tempfile.TemporaryDirectory(prefix="directive-check-") as tmp:
        src = Path(tmp) / "d.cpp"
        src.write_text("// rom: 0x02000000 Idx::a\n// rom: 0x02000004\n"
                       "// rom: 0x02000008\nint Cls::method(int x) { return x; }\n")
        got = strict.rom_directive_names(src)
        # an index-block directive gets only its own token, never the next definition
        assert got[0x02000000] == [["Idx::a"]] and got[0x02000004] == [[]], got
        assert got[0x02000008] == [["Cls::method"]], got
    result, output = check_row("docs/decomp/s11_c6.tsv", "0x02076150")
    assert result == 0 and "rows examined     : 1" in output, output
    print("PASS: TSV body bounds, sibling headers, exact names, and wrong-opcode rejection")
