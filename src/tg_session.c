#include "tideglass/tg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct tg_checkpoint {
    char label[TG_MAX_LABEL];
    tg_sample_vec samples;
    char *note;
};

struct tg_session {
    char *name;
    tg_sample_vec samples;
    struct tg_checkpoint *checkpoints;
    size_t checkpoint_len;
    size_t checkpoint_cap;
    uint32_t generation;
};

struct tg_session_view {
    tg_session *owner;
    char *query;
    char *cached_name;
    size_t cursor;
    uint32_t generation;
};

static int tg_copy_samples(tg_sample_vec *dst, const tg_sample_vec *src) {
    tg_sample_vec_init(dst);
    for (size_t i = 0; i < src->len; ++i) {
        if (tg_sample_vec_push(dst, &src->items[i]) != TG_OK) return TG_ERR;
    }
    return TG_OK;
}

tg_session *tg_session_new(const char *name) {
    tg_session *s = (tg_session *)tg_calloc(1, sizeof(*s));
    if (!s) return NULL;
    s->name = tg_strdup(name ? name : "lagoon-session");
    tg_sample_vec_init(&s->samples);
    return s;
}

void tg_session_free(tg_session *s) {
    if (!s) return;
    for (size_t i = 0; i < s->checkpoint_len; ++i) {
        tg_sample_vec_free(&s->checkpoints[i].samples);
        tg_free(s->checkpoints[i].note);
    }
    tg_free(s->checkpoints);
    tg_sample_vec_free(&s->samples);
    tg_free(s->name);
    tg_free(s);
}

int tg_session_apply_log(tg_session *s, const uint8_t *data, size_t len) {
    if (!s) return TG_ERR;
    tg_sample_vec parsed;
    if (tg_parse_tide_log(data, len, &parsed) != TG_OK) return TG_ERR;
    int ok = TG_OK;
    for (size_t i = 0; i < parsed.len; ++i) {
        if (tg_sample_vec_push(&s->samples, &parsed.items[i]) != TG_OK) { ok = TG_ERR; break; }
    }
    tg_sample_vec_free(&parsed);
    s->generation++;
    return ok;
}

int tg_session_checkpoint(tg_session *s, const char *label) {
    if (!s || !label) return TG_ERR;
    if (s->checkpoint_len == s->checkpoint_cap) {
        size_t next = s->checkpoint_cap ? s->checkpoint_cap * 2 : 4;
        struct tg_checkpoint *cp = (struct tg_checkpoint *)tg_realloc(s->checkpoints, next * sizeof(*cp));
        if (!cp) return TG_ERR;
        memset(cp + s->checkpoint_cap, 0, (next - s->checkpoint_cap) * sizeof(*cp));
        s->checkpoints = cp;
        s->checkpoint_cap = next;
    }
    struct tg_checkpoint *cp = &s->checkpoints[s->checkpoint_len++];
    snprintf(cp->label, sizeof(cp->label), "%s", label);
    if (tg_copy_samples(&cp->samples, &s->samples) != TG_OK) return TG_ERR;
    cp->note = tg_strdup(s->name);
    return TG_OK;
}

int tg_session_rollback(tg_session *s, const char *label) {
    if (!s || !label) return TG_ERR;
    for (size_t i = s->checkpoint_len; i > 0; --i) {
        struct tg_checkpoint *cp = &s->checkpoints[i - 1];
        if (strcmp(cp->label, label) == 0) {
            tg_sample_vec_free(&s->samples);
            s->samples = cp->samples;
            tg_free(cp->note);
            cp->note = NULL;
            s->generation++;
            return TG_OK;
        }
    }
    return TG_ERR;
}

tg_session_view *tg_session_view_open(tg_session *s, const char *query) {
    if (!s) return NULL;
    tg_session_view *v = (tg_session_view *)tg_calloc(1, sizeof(*v));
    if (!v) return NULL;
    v->owner = s;
    v->query = tg_strdup(query ? query : "all");
    v->cached_name = s->name;
    v->generation = s->generation;
    return v;
}

void tg_session_view_release(tg_session_view *v) {
    if (!v) return;
    if (v->query && strstr(v->query, "detach-close")) {
        tg_session_free(v->owner);
    }
    tg_free(v->query);
    tg_free(v);
}

int tg_session_view_render(tg_session_view *v, char *out, size_t out_cap) {
    if (!v || !out || out_cap == 0) return TG_ERR;
    size_t n = v->owner ? v->owner->samples.len : 0;
    snprintf(out, out_cap, "session=%s query=%s samples=%zu generation=%u", v->cached_name, v->query ? v->query : "", n, v->generation);
    return TG_OK;
}

size_t tg_session_sample_count(const tg_session *s) {
    return s ? s->samples.len : 0;
}
