"""Budgeted beam search over edits anchored to the original translation unit."""
from hashlib import sha256


def _edits(original, replacements):
    if not isinstance(replacements, list) or not replacements:
        raise ValueError('plan must be a nonempty list of [old, new] pairs')
    edits = []
    seen = set()
    for n, pair in enumerate(replacements, 1):
        if (not isinstance(pair, (list, tuple)) or len(pair) != 2
                or not all(isinstance(s, str) for s in pair)):
            raise ValueError(f'edit {n}: expected two strings')
        old, new = (s.encode() for s in pair)
        if not old or old == new:
            raise ValueError(f'edit {n}: empty search or unchanged replacement')
        if (old, new) in seen:
            raise ValueError(f'edit {n}: duplicate replacement')
        seen.add((old, new))
        start = original.find(old)
        if start < 0 or original.find(old, start + 1) >= 0:
            raise ValueError(f'edit {n}: {pair[0]!r} must occur exactly once')
        edits.append((start, start + len(old), new))
    return edits


def _apply(original, edits, ids):
    parts = []
    pos = 0
    for start, end, new in sorted(edits[i] for i in ids):
        if start < pos:
            return None
        parts.extend((original[pos:start], new))
        pos = end
    parts.append(original[pos:])
    return b''.join(parts)


def search(original, replacements, evaluate, budget, beam, stop_on_match):
    """Count baseline and rejections against budget. Labels use 1-based plan rows."""
    for name, value in [('budget', budget), ('beam', beam)]:
        if type(value) is not int or value < 1:
            raise ValueError(f'{name} must be a positive integer')
    edits = _edits(original, replacements)
    baseline = evaluate('baseline', original)
    if budget == 1 or (stop_on_match and baseline is not None and baseline[0] == 0):
        return

    seen = {sha256(original).digest()}
    parents = [(baseline, ())]
    order = range(len(edits))
    gains = {}
    while parents:
        children = []
        for score, ids in parents:
            for i in order:
                if i in ids:
                    continue
                child = tuple(sorted((*ids, i)))
                text = _apply(original, edits, child)
                if text is None:
                    continue
                digest = sha256(text).digest()
                if digest in seen:
                    continue
                seen.add(digest)
                label = 'plan:' + '+'.join(str(j + 1) for j in child)
                result = evaluate(label, text)
                if len(seen) == budget or (stop_on_match and result is not None and result[0] == 0):
                    return
                if result is None:
                    continue
                children.append((result, child))
                # Remember the best marginal cost, including gains visible only in context.
                cost = result if score is None else tuple(a - b for a, b in zip(result, score))
                gains[i] = min(gains.get(i, cost), cost)
        # Stable ties retain the trial order learned from the preceding generation.
        children.sort(key=lambda row: row[0])
        parents = children[:beam]
        # A rejected edit may compile beside a successful one; try it last.
        order = sorted(order, key=lambda i: (i not in gains, gains.get(i)))
