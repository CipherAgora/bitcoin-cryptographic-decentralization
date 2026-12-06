"""Deterministic capacity sensitivity, not a network or hardware benchmark."""
from fractions import Fraction
from math import expm1

BLOCKS_YEAR = 52_560
INTERVAL_S = 600
RESERVE_WU = 4_000  # illustrative fixed reserve, not measured overhead
LEGACY_WU = 616  # simplified one-input, two-output Schnorr reference
PQ_WU = 13_808  # CAH2 three-family small profile, hypothetical activation
DUAL_PQ_WU = 13_711


def tx_count(limit, pq_fraction=Fraction(1), pq_weight=PQ_WU):
    """Exact integer mix: pq_fraction of transactions, rounded up to a PQ tx."""
    if limit < RESERVE_WU or not 0 <= pq_fraction <= 1 or pq_weight < LEGACY_WU:
        raise ValueError('invalid scenario')
    lo, hi = 0, (limit-RESERVE_WU)//LEGACY_WU
    while lo < hi:
        n = (lo+hi+1)//2
        p = (n*pq_fraction.numerator+pq_fraction.denominator-1)//pq_fraction.denominator
        if p*pq_weight+(n-p)*LEGACY_WU <= limit-RESERVE_WU:
            lo = n
        else:
            hi = n-1
    return lo


def annual_ceiling_tb(limit):
    # Total serialized bytes <= weight. Full utilization, target cadence.
    return limit*BLOCKS_YEAR/1e12


def raw_seconds(limit, mbps):
    if limit < 0 or mbps <= 0:
        raise ValueError('invalid link scenario')
    # Worst-byte-sized block, ideal one-hop payload transfer only.
    return 8*limit/(mbps*1e6)


def competing_block_probability(seconds):
    if seconds < 0:
        raise ValueError('negative delay')
    # Poisson approximation: at least one global block in a time window.
    # NOT a stale-block rate, attacker probability, or measured propagation.
    return -expm1(-seconds/INTERVAL_S)


def verify_seconds(n, ms_per_tx, workers, efficiency):
    if n < 0 or ms_per_tx < 0 or workers < 1 or not 0 < efficiency <= 1:
        raise ValueError('invalid verification scenario')
    # Assumed aggregate CPU service cost, not measured or consensus metering.
    return n*ms_per_tx/(1000*workers*efficiency)


def main():
    assert tx_count(4_000_000)==289
    assert tx_count(40_000_000)==2896
    assert tx_count(48_000_000)==3475
    assert tx_count(4_000_000,Fraction(0))==6487
    assert tx_count(4_000_000,Fraction(1),DUAL_PQ_WU)==291
    assert tx_count(4_000_000,Fraction(1,2))==554
    assert tx_count(41_428_000)==3000
    assert tx_count(41_427_999)==2999
    assert abs(annual_ceiling_tb(40_000_000)-2.1024)<1e-12
    assert raw_seconds(40_000_000,10)==32
    assert raw_seconds(40_000_000,100)==3.2
    assert competing_block_probability(0)==0
    assert verify_seconds(3000,2,4,.75)==2
    print('MWU | 10% PQ | 50% PQ | 100% PQ | dual PQ | max TB/year | raw at 10/100/1000 Mbps (s)')
    for m in (4,8,16,24,32,40,48,64,80,128):
        w=m*1_000_000
        counts=[tx_count(w,p) for p in (Fraction(1,10),Fraction(1,2),Fraction(1))]
        links='/'.join(f'{raw_seconds(w,r):.3f}' for r in (10,100,1000))
        print(f'{m} | {counts[0]} | {counts[1]} | {counts[2]} | {tx_count(w,Fraction(1),DUAL_PQ_WU)} | {annual_ceiling_tb(w):.3f} | {links}')
    print('3000 tx, assumed 0.5/2/5 ms CPU per tx, 4 workers at 75% efficiency (s):',*[verify_seconds(3000,m,4,.75) for m in (.5,2,5)])
    print('Probability of another block in 2/5/10/30 s (%):',*[round(100*competing_block_probability(t),3) for t in (2,5,10,30)])
    print('13 deterministic scenario assertions passed')


if __name__=='__main__':
    if not __debug__:
        raise RuntimeError('run without -O')
    main()
