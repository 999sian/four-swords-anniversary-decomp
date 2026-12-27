#!/usr/bin/env python3
"""Review ARM assembly evidence in source or text disassembly (no ROM or toolchain).

  python3 tools/check_asm_provenance.py src/asm --exclude 'generated/*'
  python3 tools/check_asm_provenance.py src/carve/g_02004800.c --json

Strong = system/context operations; supporting = status or service instructions;
context = also common in compiler/linker output. Strength concerns the observed
pattern, NOT authorship. As in docs/ASM_CLASSIFICATION.md, original language
stays unknown: inline assembly, intrinsics and generated transcriptions exist.
"""
import argparse
from fnmatch import fnmatchcase
import json
from pathlib import Path
import re

from audit_public import ASM, SIGNATURE, SOURCE_SUFFIXES, brace_pairs, mask_comments, mask_source

C_TYPES = (SOURCE_SUFFIXES - {'.s'}) | {'.cc', '.cxx', '.hh', '.hxx'}
TYPES = C_TYPES | {'.s', '.asm', '.inc', '.dis', '.disasm', '.dump', '.lst', '.txt'}
NOTICE = 'Pattern evidence only; original authorship unknown. No assembly exemptions.'
NAME = r'[.$A-Za-z_][\w.$]*'
REG = r'(?:r(?:1[0-5]|\d)|ip|sl|sb|fp|lr|pc|sp)'
COND = r'(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al)?'
ADDRESS = re.compile(r'^(?:0x)?(?:[\da-f]+\s*:|[\da-f]{6,8}(?=\s))\s*(?:(?:[\da-f]{8}|[\da-f]{4}|[\da-f]{2})\s+)*', re.I)
OBJDUMP = re.compile(r'^(?:0x)?[\da-fA-F]+\s+<([^>]+)>:$')
LABEL = re.compile(rf'^\|?({NAME})\|?(?:\s*:\s*|\s+proc\b|\s+(?=(?:dcd|\.word|\.long)\s)|$)', re.I)
ASM_BODY = re.compile(ASM.pattern + r'\s*(?:(?:volatile|__volatile__?)\s*)?(?:\(|[^;{}]*?\{)')
STRING = re.compile(r'\s*"((?:\\.|[^"\\])*)"')


def blocks(path, text, imports, names):
    """Yield (scope, first line, assembly), never ordinary C statements or strings."""
    if path.suffix.lower() not in C_TYPES:
        yield None, 1, mask_source(re.sub(r'[;@][^\n]*', '', text))
        return
    if not ASM.search(text):
        return
    code = mask_source(text)
    pairs = brace_pairs(code)
    for match in SIGNATURE.finditer(code):
        names.add(match[1])
    for match in re.finditer(r'(?m)^\s*extern\s+[^;{}(]*?\b(\w+)\s*\([^;{}]*\)\s*;', code):
        imports[match[1]] = code.count('\n', 0, match.start(1)) + 1
    uncommented = None
    for match in ASM_BODY.finditer(code):
        start = match.end()
        line = code.count('\n', 0, start) + 1
        if match[0].endswith('{'):
            signature = SIGNATURE.search(match[0])
            if start - 1 in pairs:
                yield signature[1] if signature else None, line, code[start:pairs[start - 1]]
        else:
            # GNU extended asm: read only the template, not constraints or clobbers.
            if uncommented is None:
                uncommented = mask_comments(text)
            parts = []
            while literal := STRING.match(uncommented, start):
                parts.append('\n' * text.count('\n', start, literal.start(1)))
                parts.append(literal[1].replace(r'\t', ' ').replace(r'\n', ';'))
                start = literal.end()
            yield None, line, ''.join(parts)


def statements(body, first):
    # ADS ';' comments are already removed. Inline asm may use ';' separators.
    for n, raw in enumerate(body.splitlines(), first):
        for part in raw.partition('@')[0].split(';'):
            if line := part.strip():
                yield n, line


def scan_file(path, exports, branches):
    text = path.read_text(encoding='utf-8')
    lines = text.splitlines()
    names, imports, public = set(), {}, set()
    tails, findings = [], []

    def site(n):
        return {'path': str(path), 'line': n, 'text': lines[n - 1]}

    def record(pattern, strength, *numbers):
        findings.append({'pattern': pattern, 'strength': strength, 'scope': scope,
                         'evidence': [site(n) for n in dict.fromkeys(numbers)]})

    for scope, first, body in blocks(path, text, imports, names):
        previous = mode = None
        labels, pools, loads = {}, {}, []
        for n, line in statements(body, first):
            if obj := OBJDUMP.fullmatch(line):
                scope = obj[1]
                public.add(scope)
                names.add(scope)
                exports.setdefault(scope, []).append(site(n))
                previous = mode = None
                labels = {scope: n}
                continue
            line = ADDRESS.sub('', line).strip()
            if decl := re.fullmatch(rf'(import|extern|\.extern|export|\.glob(?:a)?l)\s+\|?({NAME})\|?', line, re.I):
                if decl[1].lower() in ('import', 'extern', '.extern'):
                    imports[decl[2]] = n
                else:
                    public.add(decl[2])
                continue
            if label := LABEL.match(line):
                name = label[1]
                if name.lower() == 'endp':
                    scope = None
                elif name in public or re.search(r'\sproc$', label[0], re.I):
                    scope = name
                    exports.setdefault(name, []).append(site(n))
                names.add(name)
                labels[name] = n
                previous = mode = None
                line = line[label.end():].strip()
                if not line:
                    continue
            if re.match(r'(?:dcd|\.word|\.long)\s+', line, re.I):
                for name, number in labels.items():
                    pools[name] = (number, n)
            labels.clear()
            # Preserve symbol case. Normalize only instruction spelling for the rules.
            instr = re.sub(r'\s*,\s*', ',', ' '.join(line.lower().split()))
            instr = re.sub(r'\.[nw] ', ' ', instr, count=1)
            if re.match(rf'm(?:rc|cr)2?{COND} (?:p?15|p?0xf),[^,]+,[^,]+,c(?:r)?\d+,c(?:r)?\d+', instr):
                record('cp15', 'strong', n)
            if re.fullmatch(rf'(?:mrs{COND} [^,]+,[cs]psr(?:_\w+)?|msr{COND} [cs]psr(?:_\w+)?,[^,]+)', instr):
                record('status-register', 'supporting', n)
            if (re.fullmatch(r'(?:stm|ldm)[a-z]* [^{}]+\{[^{}]+\}\s*\^', instr)
                    or re.match(rf'm(?:rs|sr){COND} .*\b(?:sp|lr|r(?:[89]|1[0-4])|spsr)_(?:svc|usr|fiq|irq|abt|und|mon|hyp)\b', instr)):
                record('banked-register', 'strong', n)
            if re.fullmatch(r'(?:subs (?:pc|r15),(?:lr|r14),#?\w+|movs (?:pc|r15),(?:lr|r14)|rfe\w* .+)', instr):
                record('exception-return', 'strong', n)
            if re.match(r'msr cpsr(?:_[fsx]*c[fsx]*)?,|cps(?:id|ie)? ', instr):
                mode = n
                if instr.startswith('cps'):
                    record('processor-state', 'strong', n)
            elif mode and n - mode <= 4 and re.match(r'(?:ldr (?:sp|r13),|(?:mov|add|sub) (?:sp|r13),(?!sp\b|r13\b|fp\b|r11\b))', instr):
                record('mode-stack-switch', 'strong', mode, n)
                mode = None
            elif re.match(r'b\w* ', instr):
                mode = None
            service = re.fullmatch(rf'(?:swi|svc){COND} #?(?:\d+|0x[\da-f]+|&[\da-f]+)', instr)
            if service:
                record('supervisor-call', 'supporting', n)
            if previous:
                before, number, was_service = previous
                if was_service and re.fullmatch(r'(?:bx (?:lr|r14)|mov pc,lr|pop \{[^}]*\bpc\})', instr):
                    findings.pop()
                    record('supervisor-wrapper', 'supporting', number, n)
                if (re.fullmatch(r'(?:(?:mov|ldr) (?:lr|r14),.+|(?:add|sub) (?:lr|r14),(?:pc|r15),.+)', before)
                        and re.fullmatch(rf'(?:(?:bx |mov (?:pc|r15),)(?!lr\b|r14\b){REG}|ldr (?:pc|r15),\[(?!sp\b|r13\b).+\])', instr)):
                    record('explicit-link-transfer', 'context', number, n)
                if (re.fullmatch(rf'mov {REG},(?:sp|r13)', before)
                        and re.fullmatch(r'mov (?:sp|r13),(?:r[0-6]|ip|r12)', instr)):
                    record('stack-exchange', 'context', number, n)
            if instr in ('bx pc', 'bx r15'):
                record('pc-state-transfer', 'context', n)
            if load := re.fullmatch(rf'ldr{COND}(?:\.[nw])?\s+{REG}\s*,\s*\|?({NAME})\|?', line, re.I):
                loads.append((scope, n, load[1]))
            if branch := re.fullmatch(rf'b(?:\.[nw])?\s+(?:#?(?:0x)?[\da-f]+\s+<({NAME})>|\|?({NAME})\|?)', line, re.I):
                tails.append((scope, n, branch[1] or branch[2]))
            previous = instr, n, service

        for scope, n, target in loads:
            if target in pools:
                record('literal-pool-label', 'context', n, *pools[target])
    for scope, n, target in tails:
        if target not in names:
            if target in imports:
                record('external-tail-branch', 'context', n, imports[target])
            else:
                branches.append((scope, site(n), target))
    return findings


def scan(path, exclude=()):
    files = 0
    findings, exports, branches = [], {}, []
    directory = path.is_dir()
    for item in sorted(path.rglob('*')) if directory else [path]:
        if directory and (item.suffix.lower() not in TYPES or not item.is_file() or item.is_symlink()):
            continue
        rel = item.relative_to(path) if directory else Path(item.name)
        if any(fnmatchcase(str(rel), pat) or any(fnmatchcase(part, pat) for part in rel.parts) for pat in exclude):
            continue
        findings.extend(scan_file(item, exports, branches))
        files += 1
    for scope, site, target in branches:
        matches = exports.get(target, [])
        if len(matches) == 1 and matches[0]['path'] != site['path']:
            findings.append({'pattern': 'external-tail-branch', 'strength': 'context', 'scope': scope,
                             'evidence': [site, matches[0]]})
    findings.sort(key=lambda f: (f['evidence'][0]['path'], f['evidence'][0]['line'], f['pattern']))
    return {'notice': NOTICE, 'files_scanned': files, 'findings': findings}


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('path', type=Path, help='file or directory to scan recursively')
    parser.add_argument('--exclude', action='append', default=[], help='relative path or component glob (repeatable)')
    parser.add_argument('--json', action='store_true', help='emit JSON instead of text')
    args = parser.parse_args(argv)
    try:
        report = scan(args.path, args.exclude)
    except (OSError, UnicodeError) as exc:
        parser.error(str(exc))
    if args.json:
        print(json.dumps(report, indent=2))
        return
    print(report['notice'])
    print(f"{report['files_scanned']} files; {len(report['findings'])} findings")
    for finding in report['findings']:
        print(f"[{finding['strength']}] {finding['pattern']} {finding['scope'] or ''}".rstrip())
        for entry in finding['evidence']:
            print(f"  {entry['path']}:{entry['line']}: {entry['text']}")


if __name__ == '__main__':
    main()
