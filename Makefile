CC ?= cc
CXX ?= c++
AR ?= ar
CFLAGS ?= -O2 -g
CXXFLAGS ?= -O2 -g
CPPFLAGS ?= -Iinclude
LDFLAGS ?=
LIBS ?= -lm
FUZZ_LDFLAGS ?=
FUZZ_MAIN = $(if $(strip $(FUZZ_LDFLAGS)),,fuzz/standalone_main.cc)
SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
FUZZERS := lagoon_session_fuzzer tide_log_fuzzer transect_route_fuzzer specimen_catalog_fuzzer current_window_fuzzer export_notebook_fuzzer filter_vm_fuzzer fragment_codec_fuzzer calibration_card_fuzzer tide_model_fuzzer geometry_pool_fuzzer csv_json_export_fuzzer

.PHONY: all clean fuzzers example
all: build/libtideglass.a example

build/%.o: src/%.c include/tideglass/tg.h
	@mkdir -p build
	$(CC) $(CPPFLAGS) $(CFLAGS) -std=c11 -Wall -Wextra -Wno-unused-function -c $< -o $@

build/libtideglass.a: $(OBJ)
	$(AR) rcs $@ $^

example: build/tg_probe
build/tg_probe: examples/tg_probe.c build/libtideglass.a
	$(CC) $(CPPFLAGS) $(CFLAGS) $< build/libtideglass.a $(LDFLAGS) $(LIBS) -o $@

fuzzers: $(FUZZERS:%=build/fuzz/%)
build/fuzz/%: fuzz/%.cc build/libtideglass.a
	@mkdir -p build/fuzz
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -std=c++11 $< $(FUZZ_MAIN) build/libtideglass.a $(FUZZ_LDFLAGS) $(LDFLAGS) $(LIBS) -o $@

clean:
	rm -rf build
