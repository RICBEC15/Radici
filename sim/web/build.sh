#!/usr/bin/env bash
# Builds the browser demo of Era 1:
#   dist/era1.wasm       the simulation core compiled to WebAssembly (with era1_api.cpp as its interface)
#   dist/era1-demo.html  the playable page, a single file with the wasm inlined
#
# Needs clang with the wasm32 target, wasm-ld and a wasm32-wasi sysroot with libc++, plus python3.
# Ubuntu 24.04: sudo apt install clang lld wasi-libc libc++-18-dev-wasm32 libc++abi-18-dev-wasm32 libclang-rt-18-dev-wasm32
set -euo pipefail

here="$(cd "$(dirname "$0")" && pwd)"
sim="$(cd "$here/.." && pwd)"
out="$here/dist"
mkdir -p "$out"
CXX="${CXX:-clang++}"
# Every source of the core (the same files as the radici_sim library), so new systems need no change here.
sources=("$sim"/src/*.cpp)

"$CXX" --target=wasm32-wasi -std=c++20 -O3 -flto -DNDEBUG -fno-exceptions -ffp-contract=off \
  -Wall -Wextra -Wno-unused-parameter \
  -mexec-model=reactor -Wl,--strip-all -Wl,-z,stack-size=1048576 \
  -I "$sim/include" \
  "${sources[@]}" "$here/era1_api.cpp" -lc++abi \
  -o "$out/era1.wasm"

python3 - "$here/index.html" "$out/era1.wasm" "$out/era1-demo.html" <<'PY'
import base64, sys
page, wasm, dest = sys.argv[1:4]
html = open(page, encoding="utf-8").read()
marker = "__ERA1_WASM_BASE64__"
if html.count(marker) != 1:
    sys.exit("index.html must contain the wasm marker exactly once")
blob = base64.b64encode(open(wasm, "rb").read()).decode("ascii")
open(dest, "w", encoding="utf-8").write(html.replace(marker, blob))
PY

echo "built $out/era1.wasm ($(wc -c < "$out/era1.wasm") bytes) and $out/era1-demo.html"
