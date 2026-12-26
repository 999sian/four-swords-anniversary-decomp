import unittest

from mutador_search import search


class SearchTests(unittest.TestCase):
    def test_learns_interactions_under_budget(self):
        # D wins alone. A ranks last alone, but gains more than B beside D.
        scores = {b'abcd': 20, b'Abcd': 19, b'aBcd': 18, b'abCd': 17, b'abcD': 16,
                  b'abCD': 9, b'aBcD': 14, b'AbcD': 9, b'AbCD': 0}
        trials = []

        def evaluate(label, text):
            trials.append((label, text))
            return scores.get(text, 30), 0, 0

        search(b'abcd', [(s, s.upper()) for s in 'abcd'], evaluate, 9, 1, False)
        self.assertEqual(trials[0], ('baseline', b'abcd'))
        self.assertEqual(trials[5:], [('plan:3+4', b'abCD'), ('plan:2+4', b'aBcD'),
                                     ('plan:1+4', b'AbcD'), ('plan:1+3+4', b'AbCD')])

    def test_second_parent_survives_secondary_score_ties(self):
        trials = []
        scores = {b'Abc': (5, 1, 0), b'aBc': (5, 0, 2), b'abC': (5, 0, 1)}

        def evaluate(label, text):
            trials.append(text)
            return scores.get(text, (10, 0, 0))

        search(b'abc', [(s, s.upper()) for s in 'abc'], evaluate, 7, 2, False)
        self.assertEqual(trials[4:], [b'aBC', b'AbC', b'ABc'])

    def test_original_offsets_overlaps_and_duplicate_bodies(self):
        trials = []

        def evaluate(label, text):
            trials.append(text)
            return 1, 0, 0

        plan = [['a', 'bb'], ['ab', 'bbb'], ['a', ''], ['bc', 'X']]
        search(b'abc', plan, evaluate, 30, 4, True)
        self.assertCountEqual(trials, [b'abc', b'bbbc', b'bc', b'aX', b'bbX', b'X'])

    def test_rejections_count_and_stop_is_optional(self):
        def evaluate(label, text):
            trials.append(text)
            return None if text in (b'ab', b'Ab') else (0, 0, 3)

        for budget, stop, expected in [(1, True, [b'ab']), (2, False, [b'ab', b'Ab']),
                                       (8, True, [b'ab', b'Ab', b'aB']),
                                       (8, False, [b'ab', b'Ab', b'aB', b'AB'])]:
            trials = []
            search(b'ab', [['a', 'A'], ['b', 'B']], evaluate, budget, 2, stop)
            self.assertEqual(trials, expected)

    def test_baseline_match(self):
        for stop, expected in [(True, [b'a']), (False, [b'a', b'b'])]:
            trials = []

            def evaluate(label, text):
                trials.append(text)
                return 0, 0, 0

            search(b'a', [['a', 'b']], evaluate, 10, 1, stop)
            self.assertEqual(trials, expected)

    def test_invalid_before_evaluation(self):
        valid = [['b', 'B']]
        for plan in [None, {}, [], ['ab'], [['a']], [['b', 1]], [['', 'x']],
                     [['b', 'b']], [['z', 'x']], [['aa', 'x']], valid * 2]:
            with self.subTest(plan=plan), self.assertRaises(ValueError):
                search(b'aaab', plan, self.fail, 1, 1, True)
        for budget, beam in [(0, 1), (1, -1), (1.5, 1), (1, True)]:
            with self.assertRaises(ValueError):
                search(b'b', valid, self.fail, budget, beam, True)


if __name__ == '__main__':
    unittest.main()
