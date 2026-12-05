#!/usr/bin/env python3
"""Illustrative, deterministic research arithmetic; not a Bitcoin verifier or mining model.

Run: python3 research/model.py
Test: python3 -m unittest discover -s research -p 'test_*.py'
All values are hypothetical except explicitly noted standardized field sizes.
"""
from fractions import Fraction


def compact_size_length(value: int) -> int:
    """Length of Bitcoin CompactSize encoding for a nonnegative uint64."""
    if not 0 <= value <= 2**64 - 1:
        raise ValueError('invalid CompactSize range')
    return 1 if value < 253 else 3 if value <= 65535 else 5 if value <= 2**32-1 else 9


def witness_vector_size(item_lengths: tuple[int, ...]) -> int:
    """Serialized size of a witness stack only; excludes all other tx data."""
    return compact_size_length(len(item_lengths)) + sum(compact_size_length(n) + n for n in item_lengths)


def expected_trials(target: int) -> Fraction:
    """Expected independent trials for a uniform 256-bit hash <= target."""
    if not 0 < target < 2**256:
        raise ValueError('invalid example target')
    return Fraction(2**256, target + 1)


def idealized_evaluation_cost(target: int, cost_per_trial: Fraction) -> Fraction:
    """Expected marginal cost only, not a network attack cost."""
    if cost_per_trial <= 0:
        raise ValueError('cost must be positive')
    return expected_trials(target) * cost_per_trial


def migration_min_blocks(outputs: int, incremental_weight_per_output: int, available_weight: int) -> int:
    """Optimistic capacity bound; ignores fees, tx overhead unless included, and input variation."""
    if outputs < 0 or incremental_weight_per_output <= 0 or available_weight <= 0:
        raise ValueError('invalid capacity')
    per_block = available_weight // incremental_weight_per_output
    if per_block == 0:
        raise ValueError('no output fits within available weight')
    return (outputs + per_block - 1) // per_block


def print_examples() -> None:
    print('ILLUSTRATIVE RESEARCH ONLY')
    print('ML-DSA-44 standardized key + signature bytes: 1312 + 2420 = 3732')
    print('Two-item witness vector, incl. count and length prefixes:', witness_vector_size((1312, 2420)), 'bytes / WU at witness weight')
    # Same expected trial count, hypothetical difference in evaluation costs.
    target = 2**246 - 1
    for label, marginal_cost in [('A', Fraction(1, 1000)), ('B', Fraction(1, 10))]:
        print(f'Lane {label}: expected trials = {expected_trials(target)}, hypothetical cost = {float(idealized_evaluation_cost(target, marginal_cost)):.3f} units')
    print('Identical trial count does not establish identical economic cost or security.')
    # Arbitrary example, not actual output sizes or UTXO count; includes per-output allocation.
    print('Hypothetical migration: 1,000,000 outputs x 1,000 WU, 2,000,000 WU/block available ->', migration_min_blocks(1_000_000, 1000, 2_000_000), 'blocks minimum')


if __name__ == '__main__':
    print_examples()
