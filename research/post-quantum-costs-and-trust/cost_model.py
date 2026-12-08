#!/usr/bin/env python3
"""Reproduce explicit byte/capacity/cost scenarios, not a node benchmark.

All network volumes, retained copies, watts and prices are chosen inputs.
ML-DSA-65 sizes are from FIPS 204; the 64-byte baseline is BIP340.
The fixed-volume scenario may not fit an unchanged BIP141 block budget.
"""

import argparse
import json
from decimal import Decimal, localcontext


def nonnegative_int(value):
    result = int(value)
    if result < 0:
        raise argparse.ArgumentTypeError("must be nonnegative")
    return result


def positive_int(value):
    result = nonnegative_int(value)
    if result == 0:
        raise argparse.ArgumentTypeError("must be positive")
    return result


def nonnegative_decimal(value):
    try:
        result = Decimal(value)
    except Exception as exc:
        raise argparse.ArgumentTypeError("must be a finite decimal") from exc
    if not result.is_finite() or result < 0:
        raise argparse.ArgumentTypeError("must be finite and nonnegative")
    return result


def decimal_string(value, places=8):
    with localcontext() as ctx:
        ctx.prec = max(40, len(str(value)) + places + 8)
        quantum = Decimal(1).scaleb(-places)
        result = format(Decimal(value).quantize(quantum), "f")
    return result.rstrip("0").rstrip(".") if "." in result else result


def scenario(args):
    signatures = args.transactions * args.signatures_per_transaction
    baseline = signatures * 64
    pq = signatures * 3309
    net = pq - baseline
    target_blocks = args.blocks_per_day * args.days
    weight_budget = args.block_weight * target_blocks
    signatures_per_block = args.block_weight // 3309
    total_target_signature_ceiling = signatures_per_block * target_blocks
    return {
        "status": "Illustrative arithmetic only; not observed network totals or a benchmark",
        "units": "Decimal GB=10^9 B, TB=10^12 B, PB=10^15 B; TiB=2^40 B",
        "inputs": {
            "transactions": args.transactions,
            "signatures_per_transaction": args.signatures_per_transaction,
            "archival_copies": args.archival_copies,
            "baseline_signature_bytes": 64,
            "pq_signature_bytes": 3309,
            "pq_public_key_bytes": 1952,
            "days": args.days,
            "target_blocks_per_day": args.blocks_per_day,
            "block_weight_limit_wu": args.block_weight,
            "assumed_average_watts": str(args.watts),
            "assumed_usd_per_kwh": str(args.usd_per_kwh),
            "assumed_usd_per_tb": str(args.usd_per_tb),
        },
        "signature_only": {
            "count": signatures,
            "size_ratio": decimal_string(Decimal(3309) / 64),
            "net_bytes_per_signature": 3245,
            "baseline_bytes_per_copy": baseline,
            "pq_bytes_per_copy": pq,
            "net_bytes_per_copy": net,
            "baseline_decimal_gb": decimal_string(Decimal(baseline) / 10**9),
            "pq_decimal_gb": decimal_string(Decimal(pq) / 10**9),
            "net_decimal_gb": decimal_string(Decimal(net) / 10**9),
            "pq_bytes_all_copies": pq * args.archival_copies,
            "net_bytes_all_copies": net * args.archival_copies,
            "pq_all_copies_decimal_tb": decimal_string(Decimal(pq * args.archival_copies) / 10**12),
            "pq_all_copies_decimal_pb": decimal_string(Decimal(pq * args.archival_copies) / 10**15),
            "net_all_copies_decimal_tb": decimal_string(Decimal(net * args.archival_copies) / 10**12),
            "net_all_copies_decimal_pb": decimal_string(Decimal(net * args.archival_copies) / 10**15),
        },
        "target_cadence_capacity": {
            "blocks": target_blocks,
            "weight_budget_wu": weight_budget,
            "loose_raw_block_envelope_decimal_gb": decimal_string(Decimal(weight_budget) / 10**9),
            "signature_only_per_block_ceiling": signatures_per_block,
            "signature_only_period_ceiling": total_target_signature_ceiling,
            "signature_only_demand_to_budget_ratio": decimal_string(Decimal(pq) / weight_budget),
            "signature_count_fits_signature_only_ceiling": signatures <= total_target_signature_ceiling,
            "limits": "Assumes one WU per signature byte, omits all other bytes, and does not implement a valid transaction. Target cadence is not an absolute calendar-year block count.",
        },
        "unit_conversion": {
            "11_39_pb_decimal_tb": "11390",
            "11_39_pb_tib": decimal_string(Decimal("11.39") * 10**15 / 2**40, 2),
        },
        "assumed_prices_only": {
            "electricity_usd_for_period": decimal_string(args.watts / 1000 * 24 * args.days * args.usd_per_kwh, 2),
            "net_raw_capacity_usd_per_copy": decimal_string(Decimal(net) / 10**12 * args.usd_per_tb, 2),
            "limits": "Not market quotes or hardware forecasts. Excludes replication, drive granularity, indexes, wear, bandwidth and labor. Fixed volume may require a different capacity design.",
        },
    }


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--transactions", type=nonnegative_int, default=153_700_000)
    parser.add_argument("--signatures-per-transaction", type=positive_int, default=1)
    parser.add_argument("--archival-copies", type=nonnegative_int, default=22_400)
    parser.add_argument("--days", type=positive_int, default=365)
    parser.add_argument("--blocks-per-day", type=positive_int, default=144)
    parser.add_argument("--block-weight", type=positive_int, default=4_000_000)
    parser.add_argument("--watts", type=nonnegative_decimal, default=Decimal("20"))
    parser.add_argument("--usd-per-kwh", type=nonnegative_decimal, default=Decimal("0.15"))
    parser.add_argument("--usd-per-tb", type=nonnegative_decimal, default=Decimal("50"))
    args = parser.parse_args()
    print(json.dumps(scenario(args), indent=2, ensure_ascii=False))


if __name__ == "__main__":
    main()
