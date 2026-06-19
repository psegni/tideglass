#!/usr/bin/env bash
set -eu
ROOT="${SRC:-$(pwd)}"
CC="${CC:-cc}"
CXX="${CXX:-c++}"
CFLAGS="${CFLAGS:--O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined}"
CXXFLAGS="${CXXFLAGS:--O1 -g -fno-omit-frame-pointer -fsanitize=address,undefined}"
LIB_FUZZING_ENGINE="${LIB_FUZZING_ENGINE:-}"
OUT="${OUT:-$ROOT/build/cflite-out}"
mkdir -p "$OUT" "$ROOT/build/cflite"
cd "$ROOT"
make clean
make CC="$CC" CXX="$CXX" CFLAGS="$CFLAGS" CXXFLAGS="$CXXFLAGS" FUZZ_LDFLAGS="$LIB_FUZZING_ENGINE" fuzzers
for f in lagoon_session_fuzzer tide_log_fuzzer transect_route_fuzzer specimen_catalog_fuzzer current_window_fuzzer export_notebook_fuzzer filter_vm_fuzzer fragment_codec_fuzzer calibration_card_fuzzer tide_model_fuzzer geometry_pool_fuzzer csv_json_export_fuzzer; do
  cp "build/fuzz/$f" "$OUT/$f"
done
