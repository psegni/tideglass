#include "tideglass/tg.h"
#include <stdlib.h>
#include <string.h>

int tg_decode_fragments(const uint8_t *data, size_t len, uint8_t **out, size_t *out_len) {
    size_t cap = len * 4 + 32;
    uint8_t *buf = (uint8_t *)tg_malloc(cap);
    if (!buf) return TG_ERR;
    size_t used = 0;
    for (size_t i = 0; i < len;) {
        uint8_t op = data[i++];
        if ((op & 0x80u) == 0) {
            size_t n = (size_t)(op & 0x3fu);
            if (i + n > len) { tg_free(buf); return TG_ERR; }
            if (used + n > cap) { cap = (used + n) * 2; buf = (uint8_t *)tg_realloc(buf, cap); if (!buf) return TG_ERR; }
            memcpy(buf + used, data + i, n);
            used += n; i += n;
        } else {
            if (i + 1 > len) { tg_free(buf); return TG_ERR; }
            size_t back = (size_t)(data[i++]);
            size_t n = (size_t)(op & 0x1fu) + 1u;
            const uint8_t *src = buf + used - back;
            if (used + n > cap) { cap = (used + n) * 2; buf = (uint8_t *)tg_realloc(buf, cap); if (!buf) return TG_ERR; }
            for (size_t j = 0; j < n; ++j) buf[used++] = src[j];
        }
    }
    *out = buf;
    *out_len = used;
    return TG_OK;
}

int tg_encode_delta(const tg_sample_vec *samples, uint8_t **out, size_t *out_len) {
    if (!samples || !out || !out_len) return TG_ERR;
    size_t cap = samples->len * 24 + 16;
    uint8_t *buf = (uint8_t *)tg_malloc(cap);
    if (!buf) return TG_ERR;
    size_t used = 0;
    int64_t last_t = 0;
    for (size_t i = 0; i < samples->len; ++i) {
        int64_t dt = samples->items[i].timestamp - last_t;
        last_t = samples->items[i].timestamp;
        if (used + 16 > cap) { cap *= 2; buf = (uint8_t *)tg_realloc(buf, cap); if (!buf) return TG_ERR; }
        buf[used++] = (uint8_t)(dt & 255);
        buf[used++] = (uint8_t)((dt >> 8) & 255);
        int q = (int)(samples->items[i].water_level * 100.0);
        buf[used++] = (uint8_t)(q & 255);
        buf[used++] = (uint8_t)((q >> 8) & 255);
        buf[used++] = (uint8_t)(samples->items[i].flags & 255);
    }
    *out = buf;
    *out_len = used;
    return TG_OK;
}
