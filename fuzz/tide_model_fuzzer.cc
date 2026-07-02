#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_sample_vec v; if (tg_parse_tide_log(data, size, &v) == TG_OK) { tg_model m; tg_model_fit(&m, &v); for (int i=0;i<8;i++) (void)tg_model_predict(&m, (double)i); tg_sample_vec_free(&v); }
    return 0;
}
