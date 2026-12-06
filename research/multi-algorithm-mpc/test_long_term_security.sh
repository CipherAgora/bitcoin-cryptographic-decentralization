#!/bin/sh
# Local arithmetic/state/real-signature reproduction only.
set -eu
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cxx=${CXX:-g++}
python3 examples/refresh_model.py
python3 examples/nonce_journal.py
$cxx -std=c++17 -O2 examples/refresh_model.cpp -o "$work/refresh" $(pkg-config --cflags --libs openssl)
"$work/refresh"
python3 examples/test_refresh_signing.py
$cxx -std=c++17 -O2 examples/test_refresh_signing.cpp -o "$work/sign" $(pkg-config --cflags --libs openssl)
"$work/sign"
