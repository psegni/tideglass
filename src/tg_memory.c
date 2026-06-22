#include "tideglass/tg.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

void *tg_malloc(size_t n) {
    if (n == 0) n = 1;
    return malloc(n);
}

void *tg_calloc(size_t count, size_t n) {
    if (count == 0 || n == 0) return calloc(1, 1);
    if (count > ((size_t)-1) / n) return NULL;
    return calloc(count, n);
}

void *tg_realloc(void *ptr, size_t n) {
    if (n == 0) n = 1;
    return realloc(ptr, n);
}

char *tg_strdup(const char *s) {
    if (!s) s = "";
    size_t n = strlen(s) + 1;
    char *out = (char *)tg_malloc(n);
    if (!out) return NULL;
    memcpy(out, s, n);
    return out;
}

void tg_free(void *ptr) {
    free(ptr);
}

uint32_t tg_digest_mix(uint32_t a, uint32_t b) {
    a ^= b + 0x9e3779b9u + (a << 6) + (a >> 2);
    a ^= a >> 16;
    a *= 0x7feb352du;
    a ^= a >> 15;
    a *= 0x846ca68bu;
    a ^= a >> 16;
    return a;
}

uint32_t tg_digest_bytes(const uint8_t *data, size_t len) {
    uint32_t h = 2166136261u;
    for (size_t i = 0; i < len; ++i) {
        h ^= data[i];
        h *= 16777619u;
        h = tg_digest_mix(h, (uint32_t)(i + 31u));
    }
    return h;
}
