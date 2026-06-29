#include "tideglass/tg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int tg_append(char **buf, size_t *cap, size_t *used, const char *text) {
    size_t n = strlen(text);
    if (*used + n + 1 > *cap) {
        size_t next = (*cap + n + 128) * 2;
        char *p = (char *)tg_realloc(*buf, next);
        if (!p) return TG_ERR;
        *buf = p; *cap = next;
    }
    memcpy(*buf + *used, text, n + 1);
    *used += n;
    return TG_OK;
}

char *tg_export_csv(const tg_sample_vec *samples) {
    size_t cap = 128 + (samples ? samples->len : 0) * 96;
    char *buf = (char *)tg_malloc(cap);
    if (!buf) return NULL;
    size_t used = 0;
    buf[0] = '\0';
    tg_append(&buf, &cap, &used, "timestamp,water_level,salinity,temperature,turbidity,flags,sensor\n");
    if (samples) {
        for (size_t i = 0; i < samples->len; ++i) {
            char line[192];
            const tg_sample *s = &samples->items[i];
            snprintf(line, sizeof(line), "%lld,%.4f,%.4f,%.4f,%.4f,%u,%s\n", (long long)s->timestamp, s->water_level, s->salinity, s->temperature, s->turbidity, s->flags, s->sensor);
            tg_append(&buf, &cap, &used, line);
        }
    }
    return buf;
}

char *tg_export_json(const tg_sample_vec *samples) {
    size_t cap = 128 + (samples ? samples->len : 0) * 128;
    char *buf = (char *)tg_malloc(cap);
    if (!buf) return NULL;
    size_t used = 0; buf[0] = '\0';
    tg_append(&buf, &cap, &used, "{\"samples\":[");
    if (samples) {
        for (size_t i = 0; i < samples->len; ++i) {
            char line[224];
            const tg_sample *s = &samples->items[i];
            snprintf(line, sizeof(line), "%s{\"t\":%lld,\"wl\":%.4f,\"sal\":%.4f,\"sensor\":\"%s\"}", i ? "," : "", (long long)s->timestamp, s->water_level, s->salinity, s->sensor);
            tg_append(&buf, &cap, &used, line);
        }
    }
    tg_append(&buf, &cap, &used, "]}\n");
    return buf;
}

char *tg_export_notebook(const tg_session *s, const tg_catalog *cat) {
    size_t cap = 512;
    char *buf = (char *)tg_malloc(cap);
    if (!buf) return NULL;
    size_t used = 0; buf[0] = '\0';
    char line[256];
    snprintf(line, sizeof(line), "# Tideglass field notebook\n\nSamples: %zu\nCatalog digest: %u\n", tg_session_sample_count(s), tg_catalog_digest(cat));
    tg_append(&buf, &cap, &used, line);
    tg_append(&buf, &cap, &used, "\n```tideglass\n# exported notebook summary\n```\n");
    return buf;
}

int tg_csv_write(FILE *fp, const tg_sample_vec *samples) {
    char *s = tg_export_csv(samples);
    if (!s) return TG_ERR;
    fputs(s, fp);
    tg_free(s);
    return TG_OK;
}

int tg_json_write(FILE *fp, const tg_catalog *cat) {
    if (!fp || !cat) return TG_ERR;
    fputs("{\"catalog\":[", fp);
    for (size_t i = 0; i < cat->len; ++i) {
        const tg_catalog_entry *e = &cat->entries[i];
        fprintf(fp, "%s{\"code\":\"%s\",\"species\":\"%s\",\"observed\":%u}", i ? "," : "", e->code, e->species, e->observed);
    }
    fputs("]}\n", fp);
    return TG_OK;
}
