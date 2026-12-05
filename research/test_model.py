import unittest
from fractions import Fraction
from model import compact_size_length, witness_vector_size, expected_trials, idealized_evaluation_cost, migration_min_blocks


class ResearchArithmeticTests(unittest.TestCase):
    def test_compact_size_boundaries(self):
        self.assertEqual([compact_size_length(n) for n in (0, 252, 253, 65535, 65536, 2**32-1, 2**32)], [1, 1, 3, 3, 5, 5, 9])

    def test_standardized_ml_dsa_fields(self):
        self.assertEqual(witness_vector_size((1312, 2420)), 3739)

    def test_uniform_trials_not_cost(self):
        t = 2**246 - 1
        self.assertEqual(expected_trials(t), 1024)
        self.assertEqual(idealized_evaluation_cost(t, Fraction(1, 10)) / idealized_evaluation_cost(t, Fraction(1, 1000)), 100)

    def test_capacity_roundup_and_reject(self):
        self.assertEqual(migration_min_blocks(1_000_000, 1000, 2_000_000), 500)
        self.assertEqual(migration_min_blocks(2001, 1000, 2_000_000), 2)
        self.assertEqual(migration_min_blocks(0, 1000, 2_000_000), 0)
        with self.assertRaises(ValueError):
            migration_min_blocks(1, 1000, 999)


if __name__ == '__main__':
    unittest.main()
