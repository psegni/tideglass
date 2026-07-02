#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    double datum, scale; tg_calibration_from_card((const char*)data, &datum, &scale); tg_sample_vec v; tg_parse_tide_log(data, size, &v); tg_calibrate_samples(&v, datum, scale); tg_sample_vec_free(&v);
    return 0;
}
