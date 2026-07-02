#define _GNU_SOURCE
#include "tideglass/tg.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
extern "C" int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size) {
    tg_route r; tg_route_plan_from_transect(data, size, &r); if (r.len > 2) (void)tg_polygon_area((const tg_point *)&r.steps[0], r.len); tg_route_free(&r);
    return 0;
}
