#!/bin/sh
set -eu
cd "$(dirname "$0")"
python3 shared/test_cah2.py
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cxx=${CXX:-g++}
$cxx -std=c++17 -O2 -pthread -Ishared multi-algorithm-signatures/examples/cah2_demo.cpp -o "$work/multi" $(pkg-config --cflags --libs openssl)
$cxx -std=c++17 -O2 -pthread -Ishared multi-algorithm-mpc/examples/cah2_demo.cpp -o "$work/mpc" $(pkg-config --cflags --libs openssl)
for mode in 0 1; do
    for ids in '1 2' '2 3' '4 2' '1 2 3' '1 2 4'; do
        # Intentional word splitting: ordered algorithm IDs.
        python3 multi-algorithm-signatures/examples/cah2_demo.py --mode "$mode" --ids $ids
        "$work/multi" "$mode" $ids
    done
done
for ids in '1 2' '1 2 3' '1 2 4'; do
    python3 multi-algorithm-mpc/examples/cah2_demo.py --ids $ids
    "$work/mpc" 0 $ids
done
