#!/usr/bin/env bash
# Host-side build + logic test for Sky Drifter. Requires a host gcc (e.g. WinLibs MinGW).
# Usage: ./run_host_test.sh [gcc-path]
set -e
cd "$(dirname "$0")/../../.."   # project root
CC="${1:-gcc}"
OUT="$(mktemp -d)"
mkdir -p "$OUT/frames"

echo "== compiling host test =="
"$CC" -std=gnu11 -O2 -fno-strict-aliasing -Iinclude -Icores/skydrift \
    cores/skydrift/adapter.c cores/skydrift/game.c cores/skydrift/render.c \
    cores/skydrift/host/host_test.c -lm -o "$OUT/host_test"

echo "== running =="
"$OUT/host_test" "$OUT/frames"

echo "== frames =="
ls -lh "$OUT/frames"
echo "Output dir: $OUT"
