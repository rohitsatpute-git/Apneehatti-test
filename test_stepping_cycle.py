#!/usr/bin/env python3
import itertools
import unittest

from stepping_cycle import stepping_cycle


def take(gen, n):
    return [next(gen) for _ in range(n)]


class SteppingCycleTests(unittest.TestCase):
    def test_sample_case_0_step_1(self):
        got = take(stepping_cycle([1, 2, 3], 1), 7)
        self.assertEqual(
            got,
            [
                (0, 1, 1),
                (1, 1, 2),
                (2, 1, 3),
                (3, 2, 1),
                (4, 2, 2),
                (5, 2, 3),
                (6, 3, 1),
            ],
        )

    def test_generator_step_2(self):
        got = take(stepping_cycle((x for x in [1, 2, 3, 4]), 2), 6)
        self.assertEqual(
            got,
            [
                (0, 1, 1),
                (1, 1, 3),
                (2, 2, 1),
                (3, 2, 3),
                (4, 3, 1),
                (5, 3, 3),
            ],
        )

    def test_step_larger_than_length(self):
        got = take(stepping_cycle([1, 2, 3], 7), 4)
        self.assertEqual(
            got,
            [
                (0, 1, 1),
                (1, 3, 2),
                (2, 5, 3),
                (3, 8, 1),
            ],
        )

    def test_list_and_generator_match(self):
        seq = [8, 6, 4, 2]
        from_list = take(stepping_cycle(seq, 2), 7)
        from_gen = take(stepping_cycle((x for x in seq), 2), 7)
        self.assertEqual(from_list, from_gen)

    def test_infinite_iterable_stays_on_pass_one(self):
        got = take(stepping_cycle(itertools.count(1), 3), 5)
        self.assertEqual(
            got,
            [
                (0, 1, 1),
                (1, 1, 4),
                (2, 1, 7),
                (3, 1, 10),
                (4, 1, 13),
            ],
        )

    def test_empty_iterable(self):
        self.assertEqual(list(stepping_cycle([], 1)), [])
        self.assertEqual(list(stepping_cycle((x for x in []), 2)), [])

    def test_single_element(self):
        got = take(stepping_cycle([42], 1), 3)
        self.assertEqual(got, [(0, 1, 42), (1, 2, 42), (2, 3, 42)])

        got = take(stepping_cycle([42], 5), 3)
        self.assertEqual(got, [(0, 1, 42), (1, 6, 42), (2, 11, 42)])

    def test_step_equals_length(self):
        got = take(stepping_cycle([1, 2, 3], 3), 4)
        self.assertEqual(
            got,
            [
                (0, 1, 1),
                (1, 2, 1),
                (2, 3, 1),
                (3, 4, 1),
            ],
        )


if __name__ == "__main__":
    unittest.main()
