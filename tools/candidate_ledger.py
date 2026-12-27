#!/usr/bin/env python3
"""Index private experiment siblings, without building, applying patches or reading ROMs.

  python3 tools/candidate_ledger.py --root "$R" -o "$R/candidate-ledger.json"
  python3 tools/candidate_ledger.py --input "$R/candidate-ledger.json" --function RTC_Init
  python3 tools/candidate_ledger.py --input ledger.json --selector 0x02f954fc -o subset.json
  python3 tools/candidate_ledger.py --preflight --function RTC_Init
  python3 tools/candidate_ledger.py --preflight --selector 0x02fa8730

Rank by smallest reported byte count, then word-only scores, then unscored
artifacts. Scores are leads, not verification: masked matches are not linked
proof. Unattributable named scores remain log rows, not claims about a file.
The experiments table summarizes logs separately, including whole-image checks.
"""
import argparse
import csv
import hashlib
import json
import os
import re
from itertools import islice
from pathlib import Path

import audit_public as audit


SKIP = {'src', 'tools', 'docs', 'build', 'dsd', 'dsd_sigtest', 'rom_assets',
        'publish', 'node_modules', '__pycache__'}
SOURCE = {'.c', '.cc', '.cpp', '.cxx', '.near'}
NUMBER = r'(?:0[xX][0-9A-Fa-f]+|\d+)'
SELECTOR = re.compile(r'\bARM[79]I?_FUNCTION\s*==\s*(' + NUMBER + r')\b')
ADDRESS = re.compile(r'(?:^|_)(0[23][a-fA-F0-9]{6})$')
HUNK = re.compile(r'^@@ -\d+(?:,\d+)? \+(\d+)(?:,\d+)? @@(.*)')


def number(value):
    return int(value, 16 if value.lower().startswith('0x') else 10)


def targets(text, changed=None):
    """Use the public audit's C/C++ grammar, retaining only changed patch bodies."""
    code = audit.mask_source(text)
    clean = audit.DIRECTIVE.sub(lambda m: ' ' * len(m[0]), code)
    braces = audit.brace_pairs(clean)
    previous = 0
    for match in audit.SIGNATURE.finditer(clean):
        if match.start() < previous or match[1] in audit.CONTROLS:
            continue
        end = braces.get(match.end() - 1, match.end()) + 1
        prefix = code[previous:match.start()]
        comments = text[previous:match.start()]
        previous = end
        if changed is not None:
            start = text.count('\n', 0, match.start()) + 1
            stop = start + text.count('\n', match.start(), end)
            if not any(start <= line <= stop for line in changed):
                continue
        indexes = SELECTOR.findall(prefix.rsplit('#endif', 1)[-1])
        rom = re.findall(r'//\s*rom:\s*(0x[\da-fA-F]+)', comments)
        selector = number(indexes[-1]) if indexes else None
        if selector is None and rom:
            selector = int(rom[-1], 16)
        yield match[1], selector


def patch_targets(agent, text):
    # Registry additions retain both the named symbol and its native selector.
    for name, index in re.findall(r'^\+src/\S+\.c\t(\w+)\t(' + NUMBER + r')\t', text, re.M):
        yield name, number(index)
    for section in re.split(r'^\+\+\+ ', text, flags=re.M)[1:]:
        header, _, body = section.partition('\n')
        path = Path(header.split('\t')[0].removeprefix('b/'))
        if path.suffix not in SOURCE or path.parts[0] != 'src' or '..' in path.parts:
            continue
        changed, additions, headings = set(), [], []
        line = None
        for row in body.splitlines():
            hunk = HUNK.match(row)
            if hunk:
                line = int(hunk[1])
                headings.extend(re.findall(r'([\w:~]+)\s*\(', hunk[2])[:1])
            elif line is not None and row.startswith((' ', '+')):
                if row.startswith('+'):
                    changed.add(line)
                additions.append(row[1:])
                line += 1
        if not changed:
            continue
        # A mid-function hunk often has no signature. Only inspect the clone's own TU.
        source = agent / path
        if source.is_file() and source.resolve().is_relative_to(agent):
            found = list(targets(source.read_text(errors='replace'), changed))
            if found:
                yield from found
                continue
        found = list(targets('\n'.join(additions)))
        yield from found or [(name, None) for name in headings if name not in audit.CONTROLS]


def artifacts(agent, inherited):
    for folder, dirs, files in os.walk(agent):
        folder = Path(folder)
        dirs[:] = sorted(d for d in dirs if d not in SKIP and not d.startswith(('.', 'extract', 'four-swords-')))
        for filename in sorted(files):
            path = folder / filename
            stem, suffix = path.stem.lower(), path.suffix.lower()
            if filename.startswith('.') or 'secure_area' in stem:
                continue
            if suffix == '.patch':
                kind = 'patch'
            elif (suffix in SOURCE and not (suffix == '.near' and stem in ('pal', 'usa', 'jpn'))) or (
                    suffix in ('', '.txt') and re.fullmatch(r'(best|near|candidate)\d*', stem)):
                kind = 'source'
            elif suffix in ('.log', '.diff', '.near') or filename == 'results.tsv' or (
                    suffix == '.txt' and re.search('proof|result|evidence|diff|score|verify', stem)):
                kind = 'log'
            elif suffix in ('.bin', '.elf', '.o') and 'proof' in folder.name.lower():
                kind = 'proof'
            else:
                continue
            if path.is_symlink() or not path.is_file():
                continue
            if kind == 'proof':
                yield path, kind, None, None
                continue
            data = path.read_bytes()
            digest = hashlib.sha256(data).hexdigest()
            if folder == agent and (filename, digest) in inherited:
                continue
            yield path, kind, digest, data.decode(errors='replace')


# mutador, my_diff, arm7i_diff and regional scoped-link transcripts.
MUTATOR = re.compile(r'^(?:MATCH|diff=(\d+)) size=\d+ (?:shape=\d+ )?(\S+) (.+)')
WORDS = re.compile(r'^(?:0x)?[\da-fA-F]{8}\s+(\S+)\s+(OK|DIFF)\s+obj=(\d+) rom=(\d+) words_differ=(\d+)')
MASKED = re.compile(r'^([\w:~]+): (\d+)/(\d+) bytes, .*: MATCH\b')
REGIONAL = re.compile(r'^(?:pal|usa|jpn)\s+(?:\S+/\S+\s+)?([\w:~]+)\s+', re.I)
DIFF = re.compile(r'(?<![-\w])(?:masked_diff|diff(?:_bytes)?|differing|bytes_differ)\s*[=: ]\s*(\d+)\b'
                  r'|\b(\d+)\s+(?:bytes? differ\b|different\b(?! words)|differing bytes?\b)', re.I)
WORD_DIFF = re.compile(r'(?:words_differ|diff_words)\s*[=:]\s*(\d+)|(\d+) different words?\b', re.I)
NAMED_SCORE = re.compile(r'^([\w:~]+?):?\s+(?=(?:masked_diff|diff|words_differ|bytes_differ)[_:= ])')


def measurements(path, text):
    """Yield (target, candidate label, unit, count, original evidence line)."""
    if path.suffix == '.tsv':
        for row in csv.DictReader(text.splitlines(), delimiter='\t'):
            name = row.get('target') or row.get('symbol') or row.get('function') or row.get('name')
            score = next((v for k, v in row.items() if k and k.startswith('masked_diff')), None)
            if name and score and score.isdecimal():
                yield name, '', 'bytes', int(score), ' '.join(filter(None, (row.get(k) for k in row if k)))
        return
    for line in text.splitlines():
        line = line.strip()
        if m := MUTATOR.match(line):
            if m[3] != 'baseline':
                yield m[2], m[3], 'bytes', int(m[1] or 0), line
        elif m := WORDS.match(line):
            # words_differ omits excess bytes and any partial trailing word.
            if m[2] == 'OK':
                yield m[1], '', 'bytes', 0, line
            elif m[3] == m[4] and int(m[5]):
                yield m[1], '', 'words', int(m[5]), line
        elif m := MASKED.match(line):
            yield m[1], '', 'bytes', 0, line
        elif not re.search(r'\b(?:image|baseline)\b(?!-diff)', line, re.I) and not line.startswith('#'):
            name = (REGIONAL.match(line) or NAMED_SCORE.match(line)
                    or re.search(r'\b(?:function|target|symbol|name)[=: ]+([\w:~]+)', line))
            label = re.search(r'(\S+\.(?:cpp|cc|c|near))\b', line)
            for regex, unit in ((WORD_DIFF, 'words'), (DIFF, 'bytes')):
                if score := regex.search(line):
                    yield name[1] if name else '', label[1] if label else '', unit, int(score[1] or score[2]), line
                    break


def rank(row):
    return (row['unit'] != 'bytes', row['diff'] is None, row['diff'] or 0,
            row['kind'] == 'log', row['result_patch'] != 'present', row['path'], row['function'])


def experiment(agent, inherited):
    logs, scores, rows = {}, {}, []
    status = 'missing'
    proof_files = 0
    for path, kind, digest, text in artifacts(agent, inherited):
        if kind == 'proof':
            proof_files += 1
            continue
        relative = str(path.relative_to(agent.parent))
        if path == agent / 'result.patch':
            status = 'present' if text.strip() else 'empty'
        if not text.strip():
            continue
        if kind == 'log':
            logs[relative] = text.rstrip().rsplit('\n', 1)[-1][:220]
            for name, label, unit, count, line in measurements(path, text):
                name = audit.cpp_source_name(name)
                # Collapse long mutador sweeps, but keep distinct scored source files.
                file = label if Path(label).suffix in SOURCE else ''
                key = name, file, unit, bool(label)
                if key not in scores or count < scores[key][0]:
                    scores[key] = count, relative, line[:220], digest
            continue
        found = set(patch_targets(agent, text) if kind == 'patch' else targets(text))
        if kind == 'source' and not found:
            found.add(('', None))
        for name, index in sorted(found, key=lambda pair: (pair[0], pair[1] or 0)):
            if index is None and (address := ADDRESS.search(name) or ADDRESS.search(path.stem)):
                index = int(address[1], 16)
            rows.append(dict(function=name, selector=index, path=relative, kind=kind, sha256=digest,
                             unit='', diff=None, evidence=''))
    for (name, file, unit, labeled), (count, log, line, digest) in scores.items():
        matches = [r for r in rows if r['kind'] != 'log'
                   and (not name or r['function'] == name or r['function'].endswith('::' + name))
                   and (not labeled or file and r['path'].endswith('/' + file.removeprefix('./')))]
        if len(matches) == 1:
            row = matches[0]
            if ((row['unit'] == unit and row['diff'] <= count)
                    or (row['unit'] == 'bytes' and unit == 'words')):
                continue
        elif name:
            address = ADDRESS.search(name)
            row = dict(function=name, selector=int(address[1], 16) if address else None,
                       path=log, kind='log', sha256=digest)
            rows.append(row)
        else:
            continue
        row.update(unit=unit, diff=count, evidence=f'{log}: {line}')
    for row in rows:
        row['result_patch'] = status
    return rows, dict(result_patch=status, logs=logs, proof_files=proof_files)


def scan(root):
    experiments, candidates, inherited = {}, [], set()
    # Frozen clones include many stale PAL/USA/JPN logs and patches. Exclude
    # byte-identical copies only; an agent may have overwritten its own pal.log.
    for base in root.glob('baseline-*'):
        if base.is_dir() and not base.is_symlink():
            for path in base.iterdir():
                if path.suffix in ('.log', '.patch', '.tsv') and not path.is_symlink() and path.is_file():
                    inherited.add((path.name, hashlib.sha256(path.read_bytes()).hexdigest()))
    for agent in sorted(root.iterdir()):
        if (agent.name.startswith(('.', 'baseline-', 'results-opt.')) or agent.name in SKIP
                or agent.is_symlink() or not agent.is_dir()):
            continue
        rows, info = experiment(agent, inherited)
        if rows or info['result_patch'] != 'missing' or info['logs'] or info['proof_files']:
            experiments[agent.name] = info
            candidates.extend(rows)
    distinct = {}
    for row in sorted(candidates, key=rank):
        key = row['function'], row['selector'], row['sha256']
        if key in distinct:
            if row['path'] != distinct[key]['path']:
                distinct[key]['duplicates'].append(row['path'])
        else:
            distinct[key] = dict(row, duplicates=[])
    return dict(experiments=experiments, candidates=list(distinct.values()))


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    source = parser.add_mutually_exclusive_group()
    source.add_argument('--root', type=Path, default=Path(os.getenv('R') or Path(__file__).resolve().parents[2]))
    source.add_argument('--input', type=Path, help='query saved JSON without rescanning or overwriting it')
    parser.add_argument('-o', '--output', type=Path, help='write this JSON and a sibling .tsv')
    parser.add_argument('--function', help='exact function name')
    parser.add_argument('--selector', type=number, help='decimal or 0x-prefixed selector/address')
    parser.add_argument('--top', type=int, default=10, help='maximum best targets to print')
    parser.add_argument('--preflight', action='store_true',
                        help='compact agent pre-flight: show best existing candidates to reuse before new work')
    args = parser.parse_args(argv)
    if args.top < 0:
        parser.error('--top must be nonnegative')
    data = json.loads(args.input.read_text()) if args.input else scan(args.root.resolve())
    rows = data['candidates'] = [r for r in data['candidates']
                                 if (not args.function or r['function'] == args.function)
                                 and (args.selector is None or r['selector'] == args.selector)]
    best = {}
    for i, row in enumerate(rows, 1):
        row['rank'] = i
        if row['function']:
            best.setdefault(row['function'], i)
    data['best'] = best
    if args.function or args.selector is not None:
        agents = {p.split('/')[0] for row in rows for p in [row['path'], *row['duplicates']]}
        data['experiments'] = {a: data['experiments'][a] for a in sorted(agents)}
    output = args.output
    if not (output or args.input or args.function or args.selector is not None):
        output = args.root / 'candidate-ledger.json'
    if output:
        if output.suffix not in ('', '.json'):
            parser.error('expected a JSON path or output stem')
        output = output.with_suffix('.json')
        output.parent.mkdir(parents=True, exist_ok=True)
        output.write_text(json.dumps(data, indent=2) + '\n')
        with output.with_suffix('.tsv').open('w', newline='') as stream:
            fields = 'rank function selector diff unit kind path result_patch evidence sha256 duplicates'.split()
            writer = csv.DictWriter(stream, fields, delimiter='\t', lineterminator='\n')
            writer.writeheader()
            for row in rows:
                writer.writerow(dict(row, duplicates=';'.join(row['duplicates'])))
    filtered = args.function or args.selector is not None
    if args.preflight:
        if not filtered:
            parser.error('--preflight requires --function and/or --selector')
        print(f'PREFLIGHT function={args.function or "*"} selector={args.selector if args.selector is not None else "*"} '
              f'candidates={len(rows)}')
        for row in rows[:max(1, args.top)]:
            score = f"{row['diff']} {row['unit']}" if row['unit'] else 'unscored'
            duplicate = f" (also: {';'.join(row['duplicates'])})" if row['duplicates'] else ''
            print(f"  reuse rank={row['rank']} {row['function']} {score} path={row['path']}{duplicate} "
                  f"patch={row['result_patch']}")
        if not rows:
            print('  no existing candidate recorded; proceed with a new search')
        return
    title = 'Ranked results' if filtered else 'Best reported per target'
    print(f'{len(rows)} candidates, {len(best)} named targets. {title}:')
    indexes = range(1, len(rows) + 1) if filtered else best.values()
    for index in islice(indexes, args.top):
        row = rows[index - 1]
        score = f"{row['diff']} {row['unit']}" if row['unit'] else 'unscored'
        print(f"{index}\t{row['function']}\t{score}\t{row['path']}")


if __name__ == '__main__':
    main()
