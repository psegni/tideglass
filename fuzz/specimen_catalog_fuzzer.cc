#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_catalog c; tg_catalog_init(&c);
    tg_catalog_load_text(&c, (const char*)data);
    if (memmem(data, size, "REF", 3)) tg_reference_catalog_seed(&c, "fuzz");
    if (size >= 2) { size_t first = data[0] % (c.len ? c.len : 1); size_t count = data[1]; char *r = tg_catalog_report_span(&c, first, count); tg_free(r); }
    tg_catalog_free(&c);
    return 0;
}
