#!/bin/sh
# Reproducible public-fixture interoperability, not production security.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cxx=${CXX:-g++}
# pkg-config output is intentionally split into compiler arguments.
$cxx -std=c++17 -O3 -pthread multi-algorithm-signatures/examples/multi_signature.cpp -o "$work/multi" $(pkg-config --cflags --libs openssl)
$cxx -std=c++17 -O3 -pthread multi-algorithm-mpc/examples/mpc_signature.cpp -o "$work/mpc" $(pkg-config --cflags --libs openssl)
python3 multi-algorithm-signatures/examples/multi_signature.py --iterations 1 --export-dir "$work/py-multi"
python3 multi-algorithm-mpc/examples/mpc_signature.py --iterations 1 --export-dir "$work/py-mpc"
"$work/multi" 1 "$work/cpp-multi"
"$work/mpc" 1 "$work/cpp-mpc"
for d in "$work"/py-multi/* "$work"/py-mpc/* "$work"/cpp-multi/* "$work"/cpp-mpc/*; do
    python3 multi-algorithm-signatures/examples/multi_signature.py --verify-dir "$d"
    python3 multi-algorithm-mpc/examples/mpc_signature.py --verify-dir "$d"
    "$work/multi" --verify-dir "$d"
    "$work/mpc" --verify-dir "$d"
    for field in tx.bin commitment.bin witness.bin; do
        cp "$d/$field" "$d/$field.original"
        # Toggle first byte without changing length: context, commitment, or header.
        python3 -c 'import sys; from pathlib import Path; p=Path(sys.argv[1]); b=p.read_bytes(); p.write_bytes(bytes([b[0]^1])+b[1:])' "$d/$field"
        if python3 multi-algorithm-signatures/examples/multi_signature.py --verify-dir "$d"; then echo "Python accepted mutation"; exit 1; fi
        if python3 multi-algorithm-mpc/examples/mpc_signature.py --verify-dir "$d"; then echo "Python MPC accepted mutation"; exit 1; fi
        if "$work/multi" --verify-dir "$d"; then echo "C++ accepted mutation"; exit 1; fi
        if "$work/mpc" --verify-dir "$d"; then echo "C++ MPC accepted mutation"; exit 1; fi
        mv "$d/$field.original" "$d/$field"
    done
done
echo "CAH1 cross-language public-fixture matrix PASS"
