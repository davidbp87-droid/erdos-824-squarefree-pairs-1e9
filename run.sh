#!/bin/sh
# Small end-to-end checks (the 10^9 run: ./h824 1000000000 work 1,2,4,6,8,10)
set -e
cd "$(dirname "$0")"
cc -O2 -o h824 h824.c -lm
cc -O2 -o verify2 verify2.c -lm
rm -rf work1e6
./h824 1000000 work1e6
./verify2 1000000 2>/dev/null
python3 verify.py table.csv
echo "ALL PASS"
