#!/bin/sh
# Optional upstream research-only reproduction. Requires explicit internet access.
# This script was not executed in the restricted benchmark environment.
# Inspect upstream source and dependencies before running in an isolated test system.
set -eu
workdir=$(mktemp -d)
trap 'rm -rf "$workdir"' EXIT
git clone https://github.com/Threshold-ML-DSA/Threshold-ML-DSA.git "$workdir/mithril"
cd "$workdir/mithril"
git checkout --detach 4b73be5fe54dd9e48f0339604e26cd9a60006523
(cd implementation && make test)
(cd threshold-mldsa-bench && go run main.go type=d iter=11 t=2 n=3 p=65)
