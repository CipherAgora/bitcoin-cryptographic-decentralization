"""Toy lifecycle and supply accounting, NOT Bitcoin consensus or cryptography.

All heights, outputs and algorithm identifiers are hypothetical. A supplied
scheme ID represents an abstract successful verification, not a signature.
Fixed schedules are assumed already adopted; no automatic activation oracle.
Amounts are integer satoshis; no real-chain data or price forecasts.
"""
from dataclasses import dataclass
from fractions import Fraction

COIN = 100_000_000


@dataclass(frozen=True)
class Algorithm:
    kind: str
    name: str
    start: int
    retire: int | None = None
    permanent: bool = False

    def __post_init__(self):
        if self.kind not in ('sig', 'pow') or not self.name or self.start < 0:
            raise ValueError('invalid algorithm')
        if self.retire is not None and self.retire <= self.start:
            raise ValueError('invalid retirement boundary')
        if self.permanent and self.retire is None:
            raise ValueError('permanent retirement needs a boundary')

    def active(self, height: int) -> bool:
        return self.start <= height and (self.retire is None or height < self.retire)


@dataclass(frozen=True)
class Output:
    value: int
    schemes: tuple[str, ...]
    threshold: int = 1

    def __post_init__(self):
        if self.value <= 0 or len(set(self.schemes)) != len(self.schemes):
            raise ValueError('invalid output')
        if not 1 <= self.threshold <= len(self.schemes):
            raise ValueError('invalid threshold')


class Schedule:
    """Toy height-indexed schedule; no mutation, ID reuse or implicit fallback."""

    def __init__(self, algorithms: tuple[Algorithm, ...]):
        keys = [(a.kind, a.name) for a in algorithms]
        if len(set(keys)) != len(keys):
            raise ValueError('duplicate algorithm identity')
        self._algorithms = tuple(algorithms)

    def lookup(self, kind: str, name: str) -> Algorithm:
        for a in self._algorithms:
            if (a.kind, a.name) == (kind, name):
                return a
        raise ValueError('unknown algorithm')

    def active(self, kind: str, height: int) -> tuple[str, ...]:
        if kind not in ('sig', 'pow') or height < 0:
            raise ValueError('invalid context')
        return tuple(sorted(a.name for a in self._algorithms
                            if a.kind == kind and a.active(height)))

    def classify(self, output: Output, height: int) -> str:
        if height < 0:
            raise ValueError('invalid height')
        entries = [self.lookup('sig', name) for name in output.schemes]
        # Only previously activated schemes may appear in an existing output.
        if any(a.start > height for a in entries):
            raise ValueError('unactivated output scheme')
        if sum(a.active(height) for a in entries) >= output.threshold:
            return 'eligible'
        # Permanent only within this assumed fixed schedule and policy. An
        # actual network would need to account for every legal recovery path.
        possible = sum(not (a.permanent and a.retire is not None
                            and height >= a.retire) for a in entries)
        return 'permanently_locked' if possible < output.threshold else 'restricted'

    def authorizes(self, output: Output, verified: tuple[str, ...], height: int) -> bool:
        if self.classify(output, height) != 'eligible':
            return False
        if len(set(verified)) != len(verified):
            return False
        active = set(self.active('sig', height))
        # Abstract successful verifications only, not actual signature checks.
        return (set(verified) <= set(output.schemes) & active
                and len(verified) >= output.threshold)

    def migrate(self, output: Output, verified: tuple[str, ...],
                target: tuple[str, ...], threshold: int, height: int) -> Output:
        if not self.authorizes(output, verified, height):
            raise ValueError('migration lacks old authorization')
        new = Output(output.value, target, threshold)
        if not set(target) <= set(self.active('sig', height)):
            raise ValueError('target scheme not active')
        return new  # Fees omitted; no new issuance, no confiscation.

    def accepts_pow_id(self, name: str, height: int) -> bool:
        # ID eligibility only; NOT proof verification or chain selection.
        return name in self.active('pow', height)

    def supply(self, outputs: tuple[Output, ...], height: int) -> dict[str, int]:
        totals = {'eligible': 0, 'restricted': 0, 'permanently_locked': 0}
        for output in outputs:
            totals[self.classify(output, height)] += output.value
        return totals


def subsidy(height: int) -> int:
    """Bitcoin-like subsidy by height; excludes unspendable genesis subsidy."""
    if height < 1:
        raise ValueError('height must be positive')
    return (50 * COIN) >> (height // 210_000)


def interval_issuance(start_height: int, blocks: int) -> int:
    """Hypothetical actually issued full subsidies, not fees or UTXO state."""
    if start_height < 0 or blocks < 0:
        raise ValueError('invalid interval')
    return sum(subsidy(h) for h in range(start_height + 1, start_height + blocks + 1))


def example_schedule() -> Schedule:
    return Schedule((Algorithm('sig', 'A', 0, 30, True),
                     Algorithm('sig', 'B', 10), Algorithm('sig', 'C', 20),
                     Algorithm('pow', 'A', 0, 30, True),
                     Algorithm('pow', 'B', 10), Algorithm('pow', 'C', 20)))


def main() -> None:
    s = example_schedule()
    for h in (0, 10, 20, 30):
        print(h, 'signatures:', s.active('sig', h), 'PoW IDs:', s.active('pow', h))
    # Three distinct toy outputs. Assume known, authorized keys and no other
    # paths. One owner migrates 700 BTC, another leaves 200 BTC, and a 100 BTC
    # 1-of-2 hybrid survives through B. No claimed real network balances.
    migrated = s.migrate(Output(700 * COIN, ('A',)), ('A',), ('B',), 1, 20)
    outputs = (migrated, Output(200 * COIN, ('A',)), Output(100 * COIN, ('A', 'B')))
    before, after = s.supply(outputs, 29), s.supply(outputs, 30)
    for label, totals in [('before', before), ('after', after)]:
        print(label, {k: v // COIN for k, v in totals.items()}, 'BTC')
    print('Conditional permanent-lock contraction:',
          Fraction(after['permanently_locked'] - before['permanently_locked'],
                   before['eligible']) * 100, '% of previously eligible stock')
    # Same hypothetical wall-time window. Fewer accepted blocks is an input,
    # NOT a prediction of what retiring a PoW algorithm would do.
    fast, slow = interval_issuance(840_000, 144), interval_issuance(840_000, 72)
    print('Illustrative subsidy issuance:', Fraction(fast, COIN), 'vs',
          Fraction(slow, COIN), 'BTC; difference:', Fraction(fast-slow, COIN), 'BTC')
    print('PoW retirement alone locks no existing coins; issuance by height unchanged.')


if __name__ == '__main__':
    main()
