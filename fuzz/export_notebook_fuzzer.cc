#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_sample_vec v; if (tg_parse_notebook_cell((const char*)data, &v) == TG_OK) { char *csv = tg_export_csv(&v); char *js = tg_export_json(&v); tg_free(csv); tg_free(js); tg_sample_vec_free(&v); }
    return 0;
}
