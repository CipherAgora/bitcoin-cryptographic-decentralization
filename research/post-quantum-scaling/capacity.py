"""Illustrative weight model, not Bitcoin serialization or consensus validation."""
from math import ceil

LIMIT = 4_000_000
BASE_BYTES = 137  # one empty-scriptSig input, two 34-byte scriptPubKeys
RESERVE_WU = 0   # intentionally optimistic: excludes header/coinbase/count
PROFILES = {
    'Schnorr key path (reference)': (64, 'existing'),
    'Schnorr + Falcon-512 padded': (1667, 'hypothetical'),
    'Schnorr + ML-DSA-44': (3836, 'hypothetical'),
    'Schnorr + ML-DSA-65': (5365, 'CAH2'),
    'Schnorr + SLH-DSA-128s': (7992, 'CAH2'),
    'Schnorr + Falcon + SLH-DSA-128s': (9556, 'hypothetical'),
    'ML-DSA-65 + SLH-DSA-128s': (13157, 'CAH2'),
    'Schnorr + ML-DSA-65 + SLH-DSA-128s': (13254, 'CAH2'),
    'Schnorr + ML-DSA-65 + SLH-DSA-128f': (22486, 'CAH2'),
}

def compact_size_bytes(n):
    if not 0 <= n < 2**64:
        raise ValueError('invalid CompactSize value')
    return 1 if n < 253 else 3 if n <= 0xffff else 5 if n <= 0xffffffff else 9


def weight(payload, base=BASE_BYTES):
    # SegWit marker+flag, witness item count (one), CompactSize, item bytes.
    return 4*base + 2 + 1 + compact_size_bytes(payload) + payload


def capacity(payload, limit=LIMIT, reserve=RESERVE_WU):
    if not 0 <= reserve <= limit:
        raise ValueError('invalid reserve')
    return (limit-reserve)//weight(payload)


def main():
    assert weight(64) == 616
    assert weight(13254) == 13808
    assert capacity(13254) == 289
    assert capacity(22486) == 173
    assert capacity(1667) == 1800
    assert capacity(13254, 40_000_000) == 2896
    assert weight(13254)*3000 == 41_424_000
    assert compact_size_bytes(252) == 1 and compact_size_bytes(253) == 3
    assert compact_size_bytes(65535) == 3 and compact_size_bytes(65536) == 5
    print('Profile | Status | Payload B | WU | vB | tx at 4M | tx at 40M')
    for name,(n,status) in PROFILES.items():
        print(f'{name} | {status} | {n} | {weight(n)} | {(weight(n)+3)//4} | {capacity(n)} | {capacity(n,40_000_000)}')
    print('Payload budget for 3000 tx:', LIMIT//3000-554)
    print('Required weight for 3000 three-family-small tx:', weight(13254)*3000)
    print('9 capacity/framing assertions passed')

if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('run without -O')
    main()
