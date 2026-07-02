#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_ring r; tg_ring_init(&r, size > 0 ? (data[0] % 32) : 8); tg_current_window_from_bytes(data, size, &r); tg_stats st; tg_stats_from_ring(&r, &st); tg_ring_free(&r);
    return 0;
}
