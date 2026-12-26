import io
from contextlib import redirect_stdout
from clasifica import classify


def test_boundary():
    rows = [('a', 'body', 32, 1), ('a', 'tail', 8, 1), ('b', 'other', 8, 1)]
    offsets = {('a', 'body'): 0, ('a', 'tail'): 32, ('b', 'other'): 32}
    out = io.StringIO()
    with redirect_stdout(out):
        classify(rows, offsets)
    hints = [line.strip() for line in out.getvalue().splitlines() if 'check boundary' in line]
    assert len(hints) == 1 and hints[0].startswith('tail:') and hints[0].endswith('after body')


if __name__ == '__main__':
    test_boundary()
