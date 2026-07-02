#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_sample s; memset(&s, 0, sizeof(s)); s.water_level = 1.5; s.salinity = 31.0; return tg_filter_eval(data, size, &s);
    return 0;
}
