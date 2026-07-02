#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_sample_vec v; if (tg_parse_tide_log(data, size, &v) == TG_OK) { char *a = tg_export_csv(&v); char *b = tg_export_json(&v); tg_free(a); tg_free(b); tg_sample_vec_free(&v); } tg_catalog c; tg_catalog_init(&c); tg_catalog_load_text(&c, (const char*)data); (void)tg_catalog_digest(&c); tg_catalog_free(&c);
    return 0;
}
