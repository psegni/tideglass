#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_route r; tg_route_plan_from_transect(data, size, &r); tg_model m; tg_model_init(&m); (void)tg_route_score(&r, &m); tg_route_free(&r);
    return 0;
}
