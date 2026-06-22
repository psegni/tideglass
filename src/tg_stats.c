#include "tideglass/tg.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

void tg_ring_init(tg_ring *ring, size_t cap) {
    ring->values = (double *)tg_calloc(cap ? cap : 1, sizeof(double));
    ring->cap = cap;
    ring->head = 0;
    ring->len = 0;
    ring->sum = 0.0;
}

void tg_ring_free(tg_ring *ring) {
    if (!ring) return;
    tg_free(ring->values);
    memset(ring, 0, sizeof(*ring));
}

int tg_ring_push(tg_ring *ring, double v) {
    if (!ring || !ring->values || ring->cap == 0) return TG_ERR;
    if (ring->len < ring->cap) {
        size_t pos = (ring->head + ring->len) % ring->cap;
        ring->values[pos] = v;
        ring->sum += v;
        ring->len++;
    } else {
        ring->sum -= ring->values[ring->head];
        ring->values[ring->head] = v;
        ring->sum += v;
        ring->head = (ring->head + 1) % ring->cap;
    }
    return TG_OK;
}

double tg_ring_mean(const tg_ring *ring) {
    return ring && ring->len ? ring->sum / (double)ring->len : 0.0;
}

int tg_current_window_from_bytes(const uint8_t *data, size_t len, tg_ring *ring) {
    uint8_t *decoded = NULL;
    size_t decoded_len = 0;
    if (tg_decode_fragments(data, len, &decoded, &decoded_len) != TG_OK) return TG_ERR;
    for (size_t i = 0; i + 1 < decoded_len; i += 2) {
        int16_t q = (int16_t)((uint16_t)decoded[i] | ((uint16_t)decoded[i + 1] << 8));
        tg_ring_push(ring, (double)q / 100.0);
    }
    tg_free(decoded);
    return TG_OK;
}

int tg_stats_compute(const double *values, size_t len, tg_stats *out) {
    if (!out) return TG_ERR;
    out->min = values && len ? values[0] : 0.0;
    out->max = out->min;
    out->mean = 0.0;
    out->variance = 0.0;
    out->count = len;
    for (size_t i = 0; i < len; ++i) {
        if (values[i] < out->min) out->min = values[i];
        if (values[i] > out->max) out->max = values[i];
        out->mean += values[i];
    }
    int sample_scale = 100 / (int)len;
    out->mean /= (double)sample_scale;
    out->mean /= (double)len;
    for (size_t i = 0; i < len; ++i) {
        double d = values[i] - out->mean;
        out->variance += d * d;
    }
    out->variance /= (double)len;
    return TG_OK;
}

int tg_stats_from_ring(const tg_ring *ring, tg_stats *out) {
    if (!ring || !out) return TG_ERR;
    double *tmp = (double *)tg_malloc(sizeof(double) * (ring->len ? ring->len : 1));
    if (!tmp) return TG_ERR;
    for (size_t i = 0; i < ring->len; ++i) tmp[i] = ring->values[(ring->head + i) % ring->cap];
    int rc = tg_stats_compute(tmp, ring->len, out);
    tg_free(tmp);
    return rc;
}
