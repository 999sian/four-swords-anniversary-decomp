#!/usr/bin/env python3
"""Exercise mwasmarm EXPORT extraction, exact-name gates, strict checks, and pool addends."""
import contextlib
import io
import shutil
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import codegen_matrix as cm  # noqa: E402
import pool_check  # noqa: E402
import verify_matches as vm  # noqa: E402
import verify_strict as strict  # noqa: E402

FIXTURE = ROOT / "tools/asm_fixture"
GOOD = (
    ("0x0208999c", "func_0208999c", "14", "fixture.s"),
    ("0x0208994c", "LookupPairDefault", "10", "fixture.s"),
    ("0x020899c8", "LookupPair", "26", "lookup_pair.s"),
)


def ledger(path, rows):
    path.write_text("".join("\t".join((*row[:3], "thumb", "MATCH", row[3], "fixture")) + "\n"
                              for row in rows))
    return vm.collect_rows([path])


def strict_run(path):
    output = io.StringIO()
    with patch.object(sys, "argv", ["verify_strict.py", str(path), "--expect", str(len(GOOD))]), \
            contextlib.redirect_stdout(output):
        result = strict.main()
    return result, output.getvalue()


def run():
    with tempfile.TemporaryDirectory(prefix="asm-source-") as td:
        tmp = Path(td)
        rows_path = tmp / "good.tsv"
        rows = ledger(rows_path, [(a, n, s, str(FIXTURE / f)) for a, n, s, f in GOOD])
        results = vm.verify(rows)
        assert len(results) == len(GOOD) and all(results[r["idx"]][0] for r in rows), results

        # Removing NOTYPE from the shared executable-symbol selector makes this fixture fail.
        original = cm.asm_label
        def without_notype(info, size, flags):
            return original(info, size, flags) and (info & 0xf) == 2
        with patch.object(cm, "asm_label", without_notype):
            removed = vm.verify(rows)
        assert not any(ok for ok, _ in removed.values()), removed

        # Negative control: one instruction differs in the exported body, and the gate rejects it.
        corrupt_dir = tmp / "corrupt"
        shutil.copytree(FIXTURE, corrupt_dir)
        source = corrupt_dir / "fixture.s"
        text = source.read_text()
        assert "MOV R2, #1" in text
        source.write_text(text.replace("MOV R2, #1", "MOV R2, #2", 1))
        corrupt_rows = ledger(tmp / "corrupt.tsv", [
            (a, n, s, str(corrupt_dir / f)) for a, n, s, f in GOOD
        ])
        failed = vm.verify(corrupt_rows)
        bad = [failed[r["idx"]] for r in corrupt_rows if r["name"] == "func_0208999c"]
        assert len(bad) == 1 and not bad[0][0] and "COMPARED" in bad[0][1], failed

        result, output = strict_run(rows_path)
        assert result == 0 and "rows examined     : 3" in output \
            and "clean (named code matches outside linker-managed bits) : 3" in output, output

        unknown_path = tmp / "unknown.tsv"
        unknown = ledger(unknown_path, [("0x020899bc", "LookupPairAlt", "10",
                                        str(FIXTURE / "fixture.s"))])
        unknown_result = vm.verify(unknown)
        assert not unknown_result[unknown[0]["idx"]][0]
        output = io.StringIO()
        with patch.object(sys, "argv", ["verify_strict.py", str(unknown_path)]), \
                contextlib.redirect_stdout(output):
            result = strict.main()
        assert result == 1 and "rows SKIPPED      : 1" in output.getvalue() \
            and "symbol not in object" in output.getvalue(), output.getvalue()

        # Multi-slot assembler pool includes local Thumb pointers (section-symbol +1 addends).
        pool_rows, mismatches, unresolved = pool_check.check(
            FIXTURE / "pool.s", ["0x0208309c"], {}, verbose=False)
        assert mismatches == unresolved == 0
        assert len(pool_rows) == 1 and pool_rows[0]["verdict"] == "CHECKED" \
            and pool_rows[0]["slots"] == 8 and pool_rows[0]["disagree"] == 0, pool_rows
        no_thumb_bit = tmp / "no_thumb_bit"
        no_thumb_bit.mkdir()
        pool_text = (FIXTURE / "pool.s").read_text()
        assert "ret1 + 1" in pool_text
        (no_thumb_bit / "thumb_0208309c.s").write_text(pool_text.replace("ret1 + 1", "ret1", 1))
        bad_pool, mismatches, unresolved = pool_check.check(
            no_thumb_bit / "thumb_0208309c.s", ["0x0208309c"], {}, verbose=False)
        assert mismatches == 1 and unresolved == 0 \
            and bad_pool[0]["disagree"] == 1, bad_pool

    print("PASS: asm NOTYPE extraction, exact exports, corrupted-body negative control, strict skip, Thumb pool pointers")


if __name__ == "__main__":
    run()
