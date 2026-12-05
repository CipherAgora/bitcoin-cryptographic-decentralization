import unittest
from lifecycle import Algorithm, Output, Schedule, COIN, example_schedule, subsidy, interval_issuance


class LifecycleTests(unittest.TestCase):
    def setUp(self):
        self.s = example_schedule()

    def test_add_coexist_retire_and_historical_context(self):
        for kind in ('sig', 'pow'):
            self.assertEqual(self.s.active(kind, 9), ('A',))
            self.assertEqual(self.s.active(kind, 10), ('A', 'B'))
            self.assertEqual(self.s.active(kind, 20), ('A', 'B', 'C'))
            self.assertEqual(self.s.active(kind, 30), ('B', 'C'))
            self.assertEqual(self.s.active(kind, 29), ('A', 'B', 'C'))

    def test_unknown_and_duplicate_ids(self):
        with self.assertRaises(ValueError):
            self.s.classify(Output(1, ('unknown',)), 20)
        with self.assertRaises(ValueError):
            Schedule((Algorithm('sig', 'A', 0), Algorithm('sig', 'A', 1)))
        self.assertFalse(self.s.accepts_pow_id('unknown', 20))
        self.assertFalse(self.s.authorizes(Output(1, ('A', 'B'), 2), ('A', 'A'), 20))

    def test_migration_requires_old_and_new_validity(self):
        old = Output(10, ('A',))
        self.assertEqual(self.s.migrate(old, ('A',), ('B',), 1, 20).value, 10)
        for verified, target, h in [(('B',), ('B',), 20), (('A',), ('C',), 10),
                                    (('A',), ('B',), 30)]:
            with self.assertRaises(ValueError):
                self.s.migrate(old, verified, target, 1, h)

    def test_hybrid_and_permanent_lock(self):
        self.assertEqual(self.s.classify(Output(1, ('A', 'B')), 30), 'eligible')
        self.assertEqual(self.s.classify(Output(1, ('A', 'B'), 2), 30), 'permanently_locked')
        self.assertFalse(self.s.authorizes(Output(1, ('A', 'B')), ('A',), 30))
        self.assertTrue(self.s.authorizes(Output(1, ('A', 'B')), ('B',), 30))

    def test_restricted_not_permanent(self):
        s = Schedule((Algorithm('sig', 'A', 0, 10),))
        self.assertEqual(s.supply((Output(50, ('A',)),), 10),
                         {'eligible': 0, 'restricted': 50, 'permanently_locked': 0})

    def test_stock_accounting_conserves_value(self):
        migrated = self.s.migrate(Output(700 * COIN, ('A',)), ('A',), ('B',), 1, 20)
        outputs = (migrated, Output(200 * COIN, ('A',)), Output(100 * COIN, ('A', 'B')))
        before, after = self.s.supply(outputs, 29), self.s.supply(outputs, 30)
        self.assertEqual(before['eligible'], 1000 * COIN)
        self.assertEqual(after['eligible'], 800 * COIN)
        self.assertEqual(after['permanently_locked'], 200 * COIN)
        self.assertEqual(sum(before.values()), sum(after.values()))
        self.assertEqual(self.s.supply(outputs, 29), before)

    def test_pow_only_retirement_does_not_lock_outputs(self):
        s = Schedule((Algorithm('sig', 'A', 0), Algorithm('pow', 'A', 0, 10, True),
                      Algorithm('pow', 'B', 5)))
        outputs = (Output(100, ('A',)),)
        self.assertTrue(s.accepts_pow_id('A', 9))
        self.assertFalse(s.accepts_pow_id('A', 10))
        self.assertTrue(s.accepts_pow_id('B', 10))
        self.assertEqual(s.supply(outputs, 9), s.supply(outputs, 10))

    def test_issuance_is_by_height_not_algorithm(self):
        self.assertEqual(subsidy(839_999), 625_000_000)
        self.assertEqual(subsidy(840_000), 312_500_000)
        self.assertEqual(interval_issuance(840_000, 144), 450 * COIN)
        self.assertEqual(interval_issuance(840_000, 72), 225 * COIN)
        self.assertEqual(interval_issuance(840_000, 0), 0)


if __name__ == '__main__':
    unittest.main()
