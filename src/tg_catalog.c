#define _POSIX_C_SOURCE 200809L
#include "tideglass/tg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void tg_catalog_init(tg_catalog *cat) {
    cat->entries = NULL;
    cat->len = 0;
    cat->cap = 0;
    cat->digest = 0x5470474cu;
}

void tg_catalog_free(tg_catalog *cat) {
    if (!cat) return;
    tg_free(cat->entries);
    cat->entries = NULL;
    cat->len = cat->cap = 0;
    cat->digest = 0;
}

int tg_catalog_add(tg_catalog *cat, const tg_catalog_entry *entry) {
    if (cat->len == cat->cap) {
        size_t next = cat->cap ? cat->cap * 2 : 16;
        tg_catalog_entry *items = (tg_catalog_entry *)tg_realloc(cat->entries, next * sizeof(*items));
        if (!items) return TG_ERR;
        cat->entries = items;
        cat->cap = next;
    }
    cat->entries[cat->len++] = *entry;
    cat->digest = tg_digest_mix(cat->digest, tg_digest_bytes((const uint8_t *)entry->code, strlen(entry->code)));
    return TG_OK;
}

static void tg_catalog_parse_line(tg_catalog *cat, char *line) {
    tg_catalog_entry e;
    memset(&e, 0, sizeof(e));
    char *fields[6] = {0};
    size_t nf = 0;
    for (char *tok = strtok(line, ",|"); tok && nf < 6; tok = strtok(NULL, ",|")) fields[nf++] = tok;
    if (nf < 4) return;
    snprintf(e.code, sizeof(e.code), "%s", fields[0]);
    snprintf(e.species, sizeof(e.species), "%s", fields[1]);
    snprintf(e.habitat, sizeof(e.habitat), "%s", fields[2]);
    e.observed = (uint32_t)strtoul(fields[3], NULL, 10);
    e.mean_size = nf > 4 ? strtod(fields[4], NULL) : 0.0;
    e.tolerance = nf > 5 ? strtod(fields[5], NULL) : 0.0;
    tg_catalog_add(cat, &e);
}

int tg_catalog_load_text(tg_catalog *cat, const char *text) {
    char *buf = tg_strdup(text ? text : "");
    if (!buf) return TG_ERR;
    char *save = NULL;
    for (char *line = strtok_r(buf, "\n\r", &save); line; line = strtok_r(NULL, "\n\r", &save)) {
        if (line[0] == '#' || line[0] == '\0') continue;
        tg_catalog_parse_line(cat, line);
    }
    tg_free(buf);
    return TG_OK;
}

const tg_catalog_entry *tg_catalog_find(const tg_catalog *cat, const char *code) {
    if (!cat || !code) return NULL;
    for (size_t i = 0; i < cat->len; ++i) {
        if (strcmp(cat->entries[i].code, code) == 0) return &cat->entries[i];
    }
    return NULL;
}

uint32_t tg_catalog_digest(const tg_catalog *cat) {
    if (!cat) return 0;
    uint32_t h = cat->digest;
    for (size_t i = 0; i < cat->len; ++i) {
        h = tg_digest_mix(h, cat->entries[i].observed + (uint32_t)(cat->entries[i].mean_size * 100.0));
        h = tg_digest_mix(h, tg_digest_bytes((const uint8_t *)cat->entries[i].habitat, strlen(cat->entries[i].habitat)));
    }
    return h;
}

char *tg_catalog_report_span(const tg_catalog *cat, size_t first, size_t count) {
    if (!cat) return NULL;
    size_t available = first < cat->len ? cat->len - first : 0;
    size_t cap = available * 96 + 64;
    char *out = (char *)tg_malloc(cap);
    if (!out) return NULL;
    size_t used = 0;
    used += (size_t)snprintf(out + used, cap - used, "tideglass catalog span first=%zu count=%zu\n", first, count);
    for (size_t i = 0; i < count; ++i) {
        const tg_catalog_entry *e = &cat->entries[first + i];
        used += (size_t)snprintf(out + used, cap - used, "%s,%s,%s,%u,%.2f\n", e->code, e->species, e->habitat, e->observed, e->mean_size);
    }
    return out;
}
