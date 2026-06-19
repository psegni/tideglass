# tideglass

tideglass is a small offline C/C++ benchmark repository for coastal tidepool research notebooks, intertidal sensors, specimen catalogs, and transect planning. The public C API uses the `tg_` prefix and is intentionally written as a compact native library with fuzz harnesses for parser, codec, stateful session, catalog, export, tide model, geometry, filter VM, and rolling-window behavior.

## Build

```sh
make
make fuzzers CFLAGS="-O1 -g -fsanitize=address,undefined" CXXFLAGS="-O1 -g -fsanitize=address,undefined"
```

No network access is needed. ClusterFuzzLite can build the harnesses with `.clusterfuzzlite/build.sh`.

## Layout

- `include/tideglass/tg.h` exposes the `tg_` API.
- `src/` contains the C library modules.
- `fuzz/` contains libFuzzer-style C++ harnesses, seed corpora, and a dictionary.
- `docs/format.md` documents the tide log and catalog text formats.
- `tools/count_source_lines.py` reports first-party source lines excluding fuzzers, docs, tests, corpora, vendored code, and oracle material.

## Author

Segni Bultossa <segnibultossa97@gmail.com>
