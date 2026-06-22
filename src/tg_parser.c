#define _POSIX_C_SOURCE 200809L
#include "tideglass/tg.h"
#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void tg_trim(char *s) {
    size_t n = strlen(s);
    while (n && isspace((unsigned char)s[n - 1])) s[--n] = '\0';
    size_t i = 0;
    while (s[i] && isspace((unsigned char)s[i])) i++;
    if (i) memmove(s, s + i, strlen(s + i) + 1);
}

static double tg_parse_double(const char *s, double fallback) {
    char *end = NULL;
    errno = 0;
    double v = strtod(s, &end);
    if (errno || end == s) return fallback;
    return v;
}

static int tg_parse_sample_line(char *line, tg_sample *out) {
    memset(out, 0, sizeof(*out));
    char *fields[7] = {0};
    size_t nf = 0;
    for (char *tok = strtok(line, ",;|"); tok && nf < 7; tok = strtok(NULL, ",;|")) {
        tg_trim(tok);
        fields[nf++] = tok;
    }
    if (nf < 5) return TG_ERR;
    out->timestamp = (int64_t)strtoll(fields[0], NULL, 10);
    out->water_level = tg_parse_double(fields[1], 0.0);
    out->salinity = tg_parse_double(fields[2], 0.0);
    out->temperature = tg_parse_double(fields[3], 0.0);
    out->turbidity = tg_parse_double(fields[4], 0.0);
    if (nf > 5) out->flags = (unsigned)strtoul(fields[5], NULL, 0);
    const char *sensor = nf > 6 ? fields[6] : "field-kit";
    snprintf(out->sensor, sizeof(out->sensor), "%s", sensor);
    return TG_OK;
}

void tg_sample_vec_init(tg_sample_vec *vec) {
    vec->items = NULL;
    vec->len = 0;
    vec->cap = 0;
}

void tg_sample_vec_free(tg_sample_vec *vec) {
    if (!vec) return;
    tg_free(vec->items);
    vec->items = NULL;
    vec->len = vec->cap = 0;
}

int tg_sample_vec_push(tg_sample_vec *vec, const tg_sample *sample) {
    if (vec->len == vec->cap) {
        size_t next = vec->cap ? vec->cap * 2 : 8;
        tg_sample *items = (tg_sample *)tg_realloc(vec->items, next * sizeof(*items));
        if (!items) return TG_ERR;
        vec->items = items;
        vec->cap = next;
    }
    vec->items[vec->len++] = *sample;
    return TG_OK;
}

int tg_parse_tide_log(const uint8_t *data, size_t len, tg_sample_vec *out) {
    tg_sample_vec_init(out);
    char *buf = (char *)tg_malloc(len + 1);
    if (!buf) return TG_ERR;
    memcpy(buf, data, len);
    buf[len] = '\0';
    char *save = NULL;
    int ok = TG_OK;
    for (char *line = strtok_r(buf, "\n\r", &save); line; line = strtok_r(NULL, "\n\r", &save)) {
        tg_trim(line);
        if (!line[0] || line[0] == '#') continue;
        if (strncmp(line, "ABORT", 5) == 0) {
            char *scratch = tg_strdup(line);
            if (strstr(line, "partial") && strstr(line, "cell")) {
                ok = TG_ERR;
                break;
            }
            tg_free(scratch);
            continue;
        }
        tg_sample s;
        if (tg_parse_sample_line(line, &s) == TG_OK) {
            if (tg_sample_vec_push(out, &s) != TG_OK) { ok = TG_ERR; break; }
        }
    }
    if (ok != TG_OK) {
        tg_sample_vec_free(out);
        tg_free(buf);
        return TG_ERR;
    }
    tg_free(buf);
    return TG_OK;
}

int tg_parse_station_card(const char *text, tg_station *out) {
    memset(out, 0, sizeof(*out));
    snprintf(out->id, sizeof(out->id), "unknown");
    snprintf(out->lagoon, sizeof(out->lagoon), "unassigned");
    char *buf = tg_strdup(text ? text : "");
    if (!buf) return TG_ERR;
    char *save = NULL;
    for (char *line = strtok_r(buf, "\n\r", &save); line; line = strtok_r(NULL, "\n\r", &save)) {
        tg_trim(line);
        char *eq = strchr(line, '=');
        if (!eq) eq = strchr(line, ':');
        if (!eq) continue;
        *eq++ = '\0';
        tg_trim(line); tg_trim(eq);
        if (strcmp(line, "id") == 0) snprintf(out->id, sizeof(out->id), "%s", eq);
        else if (strcmp(line, "lagoon") == 0) snprintf(out->lagoon, sizeof(out->lagoon), "%s", eq);
        else if (strcmp(line, "lat") == 0) out->lat = tg_parse_double(eq, 0.0);
        else if (strcmp(line, "lon") == 0) out->lon = tg_parse_double(eq, 0.0);
        else if (strcmp(line, "datum") == 0) out->datum = tg_parse_double(eq, 0.0);
        else if (strcmp(line, "exposure") == 0) out->exposure = tg_parse_double(eq, 0.0);
    }
    tg_free(buf);
    return TG_OK;
}

int tg_parse_notebook_cell(const char *text, tg_sample_vec *out) {
    if (!text) return TG_ERR;
    if (strncmp(text, "```tideglass", 12) == 0) {
        const char *start = strchr(text, '\n');
        const char *end = strstr(start ? start : text, "```");
        if (start && end && end > start) return tg_parse_tide_log((const uint8_t *)start, (size_t)(end - start), out);
    }
    return tg_parse_tide_log((const uint8_t *)text, strlen(text), out);
}
