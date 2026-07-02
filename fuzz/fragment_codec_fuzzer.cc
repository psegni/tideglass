#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    uint8_t *out = NULL; size_t out_len = 0; if (tg_decode_fragments(data, size, &out, &out_len) == TG_OK) tg_free(out);
    return 0;
}
