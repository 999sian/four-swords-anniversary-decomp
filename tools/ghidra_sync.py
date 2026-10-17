#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.10,<3.14"
# dependencies = ["pyghidra==3.1.0"]
# ///
"""Push the project's symbol knowledge into the writable Ghidra project ghidra/k4s_llm.

    tools/ghidra_sync.py [projects_dir [project_name]]     # default: ghidra k4s_llm

Sources, in rising authority:
  dsd/arm9/symbols.txt   every function (entry, ARM/Thumb TMode, size) and every data/label
                         symbol as a label; a .bss block gives the bss symbols an address.
  docs/decomp/*.tsv      the claim ledgers (verify_matches.claim_files). A `true start 0x.., size
                         0x..` note on ANY row is an exact boundary: functions starting inside it are
                         dsd split errors and are removed. MATCH rows add their function and name it,
                         unless build/verified-current.json records the row as failed (hand-written .s
                         rows are not in that JSON; their unit gate verified them).
Bodies end where the next function starts, so functions Ghidra's analysis created at call targets
inside a dsd extent are kept. Names are IMPORTED; a USER_DEFINED name (pyghidra-mcp rename_function)
survives unless dsd or a ledger has a real, non-placeholder name for it. CodeWarrior-mangled names
are demangled (name + signature). Idempotent: rerun after any rename in dsd or the ledgers.

Ghidra locks an open project: stop tools/ghidra_mcp_serve.sh first.
"""
import bisect
import collections
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TOOLS = ROOT / 'tools'
sys.path.insert(0, str(TOOLS))
import verify_matches as vm  # noqa: E402  the verifier's claim-file and boundary semantics
# tools/ghidra/ (our Java scripts) would shadow Ghidra's `ghidra` Java package
sys.path[:] = [p for p in sys.path if Path(p or '.').resolve() != TOOLS]

os.environ.setdefault('GHIDRA_INSTALL_DIR', str(Path.home() / '.local/opt/ghidra_12.1.4_PUBLIC'))
CODE_START = 0x02004800          # below it the secure-area blob (as tools/ghidra/ApplyModes.java)
BSS = (0x02127600, 0x021870c0)   # file end .. static_bss_end (module params word at 0x02004ff4)
SYM = re.compile(r'^(\S+) kind:(\w+)(?:\(([^)]*)\))?\s+addr:(0x[0-9a-fA-F]+)')
TRUE_START = re.compile(r'true start (0x[0-9a-f]+), size (0x[0-9a-f]+)')  # verify_matches.resolve's
PLACEHOLDER = re.compile(r'(func|Func|FUN|F|sub|data|DAT|LAB)_[0-9a-fA-F]{8}(_\w+)?|\.L_[0-9a-fA-F]+')
NAME = re.compile(r'~?[A-Za-z_$][\w$]*(::~?[A-Za-z_$][\w$]*)*')


def placeholder(name):
    return PLACEHOLDER.fullmatch(name.split('::')[-1]) is not None


def ledger_name(raw):
    """Name columns often carry prose ('Foo::Foo [C2] (true start ...)'): first real name before ( or [."""
    for tok in re.split(r'[(\[]', raw, maxsplit=1)[0].split():
        if NAME.fullmatch(tok) and not placeholder(tok):
            return tok
    return None


def load_dsd():
    funcs, labels = {}, collections.defaultdict(list)
    for line in (ROOT / 'dsd/arm9/symbols.txt').read_text().splitlines():
        m = SYM.match(line)
        if not m:
            continue
        opts, addr = (m[3] or '').split(','), int(m[4], 16)
        if m[2] == 'function':
            funcs[addr] = (m[1], opts[0] == 'thumb', next(int(o[5:], 16) for o in opts if o.startswith('size=')))
        else:
            labels[addr].append(m[1])
    return funcs, labels


def load_ledgers(syms, n, conflicts):
    """({start: (size, thumb)} exact boundaries, {start: (size, thumb)} MATCH extents, {start: name})."""
    verdict = {(r['addr'].lower(), r['name'], r['source']): r['ok']
               for r in json.loads((ROOT / 'build/verified-current.json').read_text())['rows']}
    exact, extent, names = {}, {}, {}
    for t in vm.claim_files():
        for i, line in enumerate(t.read_text().splitlines(), 1):
            f = line.split('\t')
            if len(f) < 6 or not re.fullmatch(r'0x[0-9a-fA-F]+', f[0].strip()):
                continue
            row = {'addr': f[0].strip(), 'name': f[1], 'size': f[2], 'mode': f[3],
                   'notes': f[6] if len(f) > 6 else ''}
            fixed = TRUE_START.search(row['notes'] + ' ' + row['name'])
            match = f[4].strip() == 'MATCH'
            if not (fixed or match):
                continue
            where = f'{t.name}:{i}'
            try:
                start, size, thumb = vm.resolve(row, syms)
            except ValueError:  # a size column like '-'
                conflicts.append(f'{where}: no size for {row["addr"]}')
                continue
            if start not in syms:  # resolve() calls an unlisted start ARM; the row knows its mode
                thumb = row['mode'].strip() == 'thumb'
            if not size and re.fullmatch(r'\s*(0x[0-9a-fA-F]+|\d+)\s*', row['size']):
                size = vm.parse_size(row['size'])
            if fixed and exact.setdefault(start, (size, thumb)) != (size, thumb):
                conflicts.append(f'{where}: second boundary for {start:#010x} ignored')
            if not match:
                continue
            ok = verdict.get((row['addr'].lower(), f[1], f[5].strip()))
            n['ledger MATCH rows ' + {True: 'verified in JSON', False: 'FAILED in JSON (skipped)',
                                      None: 'not in JSON (.s units)'}[ok]] += 1
            if ok is False:
                continue
            extent.setdefault(start, (size, thumb))
            name = ledger_name(f[1])
            if name and names.setdefault(start, name) != name:
                conflicts.append(f'{where}: {start:#010x} also named {name!r}, kept {names[start]!r}')
    return exact, extent, names


def demangle(name):
    from ghidra.app.util.demangler import DemangledException
    from ghidra.app.util.demangler.gnu import GnuDemangler, GnuDemanglerFormat, GnuDemanglerOptions
    if not (name.startswith('_Z') or '__' in name[1:]):
        return None
    # Itanium names by the current demangler, CodeWarrior's cfront-style ones by the old gnu-v2 one
    opts = (GnuDemanglerOptions(GnuDemanglerFormat.AUTO, False) if name.startswith('_Z')
            else GnuDemanglerOptions(GnuDemanglerFormat.ARM, True))
    opts.setDemangleOnlyKnownPatterns(False)
    g = GnuDemangler()
    try:
        return g.demangle(g.createMangledContext(name, opts, None, None))
    except DemangledException:
        return None


def sync(program, n, conflicts, notes):
    from ghidra.app.cmd.disassemble import ArmDisassembleCommand
    from ghidra.app.cmd.function import CreateFunctionCmd
    from ghidra.app.util import NamespaceUtils
    from ghidra.app.util.demangler import DemanglerOptions
    from ghidra.program.model.address import AddressSet
    from ghidra.program.model.symbol import SourceType, SymbolType
    from ghidra.util.task import TaskMonitor
    from java.math import BigInteger

    dsd_funcs, dsd_labels = load_dsd()
    syms = {a: ('thumb' if t else 'arm', s) for a, (_, t, s) in dsd_funcs.items()}
    exact, extent, ledger_names = load_ledgers(syms, n, conflicts)
    A = program.getAddressFactory().getDefaultAddressSpace().getAddress
    fm, st, listing, mem = (program.getFunctionManager(), program.getSymbolTable(),
                            program.getListing(), program.getMemory())
    ctx = program.getProgramContext()
    tmode = ctx.getRegister('TMode')
    mon = TaskMonitor.DUMMY

    if mem.getBlock(A(BSS[0])) is None:
        block = mem.createUninitializedBlock('.bss', A(BSS[0]), BSS[1] - BSS[0], False)
        block.setRead(True)
        block.setWrite(True)
        n['.bss block created'] += 1

    # wanted functions: entry -> [size (0 = keep Ghidra's flow body), thumb]
    want = {a: [s, t] for a, (_, t, s) in dsd_funcs.items() if a >= CODE_START}
    for a, (s, t) in extent.items():
        w = want.setdefault(a, [s, t])
        w[0] = w[0] or s
    want.update({a: [s, t] for a, (s, t) in exact.items()})
    existing = {f.getEntryPoint().getOffset(): f for f in fm.getFunctions(True)}

    # inside a true-start boundary, an entry nothing calls is a dsd split error; a called one is a
    # real entry the ledger's extent runs through (Ghidra cannot overlap functions): it stays
    calls = program.getReferenceManager().getReferencesTo
    starts = sorted(set(want) | set(existing))
    doomed = set()
    for a, (s, _) in exact.items():
        for b in starts[bisect.bisect_right(starts, a):bisect.bisect_left(starts, a + s)]:
            if b in existing and any(r.getReferenceType().isCall() for r in calls(A(b))):
                notes.append(f'{a:#010x}: true-start extent clipped at called entry {b:#010x}')
            else:
                doomed.add(b)
    for a in sorted(doomed):
        f = existing.pop(a, None)
        notes.append(f'removed uncalled {a:#010x} {f.getName() if f else ""}: inside a true-start boundary')
        want.pop(a, None)
        if f:
            fm.removeFunction(A(a))
            n['functions removed (inside a true-start boundary)'] += 1

    entries = sorted(set(want) | set(existing))
    final = {}
    for i, a in enumerate(entries):
        end = entries[i + 1] if i + 1 < len(entries) else 1 << 32
        if want.get(a, [0])[0]:
            final[a] = AddressSet(A(a), A(min(a + want[a][0], end) - 1))
        else:
            body = existing[a].getBody() if a in existing else CreateFunctionCmd.getFunctionBody(program, A(a), mon)
            final[a] = body.intersectRange(A(a), A(end - 1))
            if final[a].isEmpty():
                final[a] = AddressSet(A(a))
    # shrink everything first, so no body grows into a neighbour that has not shrunk yet
    for a, f in existing.items():
        shrunk = f.getBody().intersect(final[a])
        if not f.getBody().hasSameAddresses(final[a]) and shrunk.contains(A(a)):
            f.setBody(shrunk)
    for a in entries:
        if a in want and mem.getBlock(A(a)) is not None and mem.getBlock(A(a)).isInitialized():
            thumb, body = want[a][1], final[a]
            modes = {0 if v is None else v.intValue()
                     for v in (ins.getValue(tmode, False) for ins in listing.getInstructions(body, True))}
            n['thumb functions' if thumb else 'arm functions'] += 1
            if modes != {int(thumb)} or listing.getInstructionAt(A(a)) is None:
                listing.clearCodeUnits(A(a), body.getMaxAddress(), False)
                ctx.setValue(tmode, A(a), body.getMaxAddress(), BigInteger.valueOf(int(thumb)))
                ArmDisassembleCommand(A(a), body, thumb).applyTo(program, mon)
                n['thumb ranges (re)set' if thumb else 'arm ranges (re)set'] += 1
        f = existing.get(a)
        try:
            if f is None:
                fm.createFunction(None, A(a), final[a], SourceType.DEFAULT)
                n['functions created'] += 1
            elif not f.getBody().hasSameAddresses(final[a]):
                f.setBody(final[a])
                n['function bodies changed'] += 1
        except Exception as e:  # OverlappingFunctionException, entry not code
            conflicts.append(f'function {a:#010x}: {e}')

    # names: ledger MATCH name > dsd function name > dsd label > func_XXXXXXXX for ledger-only entries
    labels = collections.defaultdict(set)
    for a, names in dsd_labels.items():
        labels[a].update(names)
    targets = {}
    for a in entries:
        f = fm.getFunctionAt(A(a))
        name = (ledger_names.get(a) or dsd_funcs.get(a, (None,))[0] or next(iter(sorted(dsd_labels.get(a, []))), None)
                or (f'func_{a:08x}' if a in want else None))
        if f is None or name is None:
            continue
        if f.getSymbol().getSource() == SourceType.USER_DEFINED and placeholder(name):
            n['user-defined names kept'] += 1
            continue
        d = demangle(name)
        if d is not None:
            labels[a].add(name)
            n['names demangled'] += 1
            name = (f'{d.getNamespace()}::' if d.getNamespace() else '') + d.getName()
            # once, so a later prototype edit survives resyncs; before the naming pass, which
            # undoes what applyTo does to other functions of the class
            if f.getName(True) != name:
                d.applyTo(program, A(a), DemanglerOptions(), mon)
        targets[a] = (f, name)
    used = collections.defaultdict(list)
    for a, (f, name) in targets.items():
        path, _, base = name.rpartition('::')
        try:
            ns = (NamespaceUtils.createNamespaceHierarchy(path, None, program, SourceType.IMPORTED)
                  if path else program.getGlobalNamespace())
            if f.getName(True) != name:
                f.getSymbol().setNameAndNamespace(base, ns, SourceType.IMPORTED)
                n['functions renamed'] += 1
        except Exception as e:  # DuplicateNameException, InvalidInputException
            conflicts.append(f'name {name!r} at {a:#010x}: {e}')
            continue
        used[name].append(a)
        labels[a].discard(name)
        dsd_name = dsd_funcs.get(a, (None,))[0]
        if dsd_name and dsd_name != name:
            labels[a].add(dsd_name)  # the dsd name stays searchable
    n['functions named'] = sum(map(len, used.values()))
    for name, addrs in used.items():
        if len(addrs) > 1:  # e.g. the D0/D1/D2 destructor variants; look such names up by address
            notes.append(f'duplicate name {name!r} at ' + ', '.join(f'{a:#010x}' for a in addrs))
            n['duplicate function names'] += 1

    # labels: create the wanted ones, drop IMPORTED labels nobody wants any more (renames)
    for a, names in labels.items():
        if not mem.contains(A(a)):
            n['labels outside memory'] += len(names)
            continue
        for name in sorted(names):
            s = st.getGlobalSymbol(name, A(a))
            if s is None:
                s = st.createLabel(A(a), name, SourceType.IMPORTED)
                n['labels created'] += 1
            primary = st.getPrimarySymbol(A(a))
            if (primary is not None and primary != s and primary.getSymbolType() != SymbolType.FUNCTION
                    and (not placeholder(name) or primary.getSource() == SourceType.DEFAULT)):
                s.setPrimary()
    for s in list(st.getAllSymbols(False)):
        if (s.getSymbolType() == SymbolType.LABEL and s.getSource() == SourceType.IMPORTED
                and mem.contains(s.getAddress()) and s.getName() not in labels.get(s.getAddress().getOffset(), ())):
            s.delete()
            n['stale labels removed'] += 1
    n['dsd functions'] = len(dsd_funcs)
    n['dsd data/label symbols'] = sum(map(len, dsd_labels.values()))
    n['functions total'] = fm.getFunctionCount()


def main():
    import pyghidra
    pyghidra.start()
    from ghidra.util.task import TaskMonitor
    pdir = Path(sys.argv[1] if len(sys.argv) > 1 else ROOT / 'ghidra').resolve()
    pname = sys.argv[2] if len(sys.argv) > 2 else 'k4s_llm'
    try:
        project = pyghidra.open_project(str(pdir), pname)
    except Exception as e:  # LockException: the MCP server has it open
        sys.exit(f'cannot open {pdir}/{pname}: {e}\nstop tools/ghidra_mcp_serve.sh first')
    n, conflicts, notes = collections.Counter(), [], []
    try:
        with pyghidra.program_context(project, '/arm9.bin') as program:
            with pyghidra.transaction(program, 'tools/ghidra_sync.py'):
                sync(program, n, conflicts, notes)
            program.save('tools/ghidra_sync.py', TaskMonitor.DUMMY)
    finally:
        project.close()
    for c in notes:
        print('note:', c)
    for c in conflicts:
        print('conflict:', c)
    for k in sorted(n):
        print(f'{n[k]:7d}  {k}')
    print(f'{len(conflicts):7d}  conflicts')


if __name__ == '__main__':
    main()
