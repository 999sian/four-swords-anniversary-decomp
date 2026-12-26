"""Ranking regressions for mutador's secondary instruction heuristic."""
import unittest

from mutador_shape import penalty


class ShapeTest(unittest.TestCase):
    def test_registers_cost_less_than_opcode_or_immediate(self):
        # ADD register, LDR immediate, Thumb ADD register and MOV immediate.
        for thumb, base, renamed, changed in (
            (False, '020081e0', '053084e0', '020041e0'),
            (False, '040091e5', '043092e5', '080091e5'),
            (True, '8818', '6319', '881a'),
            (True, '0420', '0427', '0520'),
        ):
            with self.subTest(base=base):
                target = bytes.fromhex(base)
                cost = penalty(bytes.fromhex(renamed), target, thumb)
                self.assertGreater(cost, 0)
                self.assertLess(cost, penalty(bytes.fromhex(changed), target, thumb))

    def test_adjacent_swap_beats_two_unrelated_instructions(self):
        for thumb, first, second in ((False, '020081e0', '043094e5'), (True, '0420', '6319')):
            a, b = bytes.fromhex(first), bytes.fromhex(second)
            target = a + b + a
            swap = penalty(b + a + a, target, thumb)
            self.assertGreater(swap, 0)
            self.assertLess(swap, penalty(bytes(len(a + b)) + a, target, thumb))

    def test_tails_and_partial_words(self):
        for thumb in (False, True):
            for a, b in ((b'', b'x'), (b'abcd', b'abcdefgh'), (b'abcde', b'abcdf'),
                         (b'abc', b'abcd'), (b'abc', b'abx')):
                self.assertEqual(penalty(a, a, thumb), 0)
                self.assertGreater(penalty(a, b, thumb), 0)
                self.assertEqual(penalty(a, b, thumb), penalty(b, a, thumb))


if __name__ == '__main__':
    unittest.main()
