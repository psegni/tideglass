#ifndef TIDEGLASS_TG_H
#define TIDEGLASS_TG_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

#define TG_VERSION_MAJOR 0
#define TG_VERSION_MINOR 9
#define TG_MAX_NAME 64
#define TG_MAX_LABEL 96
#define TG_MAX_NOTES 256
#define TG_OK 0
#define TG_ERR -1

typedef struct tg_point {
    double x;
    double y;
} tg_point;

typedef struct tg_rect {
    double min_x;
    double min_y;
    double max_x;
    double max_y;
} tg_rect;

typedef struct tg_sample {
    int64_t timestamp;
    double water_level;
    double salinity;
    double temperature;
    double turbidity;
    unsigned flags;
    char sensor[TG_MAX_NAME];
} tg_sample;

typedef struct tg_sample_vec {
    tg_sample *items;
    size_t len;
    size_t cap;
} tg_sample_vec;

typedef struct tg_station {
    char id[TG_MAX_NAME];
    char lagoon[TG_MAX_NAME];
    double lat;
    double lon;
    double datum;
    double exposure;
} tg_station;

typedef struct tg_catalog_entry {
    char code[TG_MAX_NAME];
    char species[TG_MAX_LABEL];
    char habitat[TG_MAX_LABEL];
    uint32_t observed;
    double mean_size;
    double tolerance;
} tg_catalog_entry;

typedef struct tg_catalog {
    tg_catalog_entry *entries;
    size_t len;
    size_t cap;
    uint32_t digest;
} tg_catalog;

typedef struct tg_ring {
    double *values;
    size_t cap;
    size_t head;
    size_t len;
    double sum;
} tg_ring;

typedef struct tg_session tg_session;
typedef struct tg_session_view tg_session_view;

typedef struct tg_route_step {
    tg_point p;
    double dwell;
    double risk;
    char label[TG_MAX_LABEL];
} tg_route_step;

typedef struct tg_route {
    tg_route_step *steps;
    size_t len;
    size_t cap;
    double score;
} tg_route;

typedef struct tg_stats {
    double min;
    double max;
    double mean;
    double variance;
    size_t count;
} tg_stats;

typedef struct tg_model {
    double amplitude[8];
    double phase[8];
    double datum;
    double drift;
    size_t terms;
} tg_model;

void *tg_malloc(size_t n);
void *tg_calloc(size_t count, size_t n);
void *tg_realloc(void *ptr, size_t n);
char *tg_strdup(const char *s);
void tg_free(void *ptr);
uint32_t tg_digest_bytes(const uint8_t *data, size_t len);
uint32_t tg_digest_mix(uint32_t a, uint32_t b);

void tg_sample_vec_init(tg_sample_vec *vec);
void tg_sample_vec_free(tg_sample_vec *vec);
int tg_sample_vec_push(tg_sample_vec *vec, const tg_sample *sample);
int tg_parse_tide_log(const uint8_t *data, size_t len, tg_sample_vec *out);
int tg_parse_station_card(const char *text, tg_station *out);
int tg_parse_notebook_cell(const char *text, tg_sample_vec *out);
int tg_decode_fragments(const uint8_t *data, size_t len, uint8_t **out, size_t *out_len);
int tg_encode_delta(const tg_sample_vec *samples, uint8_t **out, size_t *out_len);

tg_session *tg_session_new(const char *name);
void tg_session_free(tg_session *s);
int tg_session_apply_log(tg_session *s, const uint8_t *data, size_t len);
int tg_session_checkpoint(tg_session *s, const char *label);
int tg_session_rollback(tg_session *s, const char *label);
tg_session_view *tg_session_view_open(tg_session *s, const char *query);
void tg_session_view_release(tg_session_view *v);
int tg_session_view_render(tg_session_view *v, char *out, size_t out_cap);
size_t tg_session_sample_count(const tg_session *s);

void tg_catalog_init(tg_catalog *cat);
void tg_catalog_free(tg_catalog *cat);
int tg_catalog_add(tg_catalog *cat, const tg_catalog_entry *entry);
int tg_catalog_load_text(tg_catalog *cat, const char *text);
const tg_catalog_entry *tg_catalog_find(const tg_catalog *cat, const char *code);
uint32_t tg_catalog_digest(const tg_catalog *cat);
char *tg_catalog_report_span(const tg_catalog *cat, size_t first, size_t count);
size_t tg_reference_catalog_seed(tg_catalog *cat, const char *region);

void tg_ring_init(tg_ring *ring, size_t cap);
void tg_ring_free(tg_ring *ring);
int tg_ring_push(tg_ring *ring, double v);
double tg_ring_mean(const tg_ring *ring);
int tg_current_window_from_bytes(const uint8_t *data, size_t len, tg_ring *ring);
int tg_stats_compute(const double *values, size_t len, tg_stats *out);
int tg_stats_from_ring(const tg_ring *ring, tg_stats *out);

void tg_model_init(tg_model *model);
int tg_model_fit(tg_model *model, const tg_sample_vec *samples);
double tg_model_predict(const tg_model *model, double hour);
int tg_calibrate_samples(tg_sample_vec *samples, double datum, double scale);
int tg_calibration_from_card(const char *card, double *datum, double *scale);

double tg_point_distance(tg_point a, tg_point b);
double tg_polygon_area(const tg_point *pts, size_t n);
int tg_rect_intersect(tg_rect a, tg_rect b, tg_rect *out);
int tg_route_init(tg_route *route);
void tg_route_free(tg_route *route);
int tg_route_add(tg_route *route, tg_point p, double dwell, const char *label);
int tg_route_plan_from_transect(const uint8_t *data, size_t len, tg_route *out);
double tg_route_score(const tg_route *route, const tg_model *model);

int tg_filter_eval(const uint8_t *program, size_t len, const tg_sample *sample);
char *tg_export_csv(const tg_sample_vec *samples);
char *tg_export_json(const tg_sample_vec *samples);
char *tg_export_notebook(const tg_session *s, const tg_catalog *cat);
int tg_csv_write(FILE *fp, const tg_sample_vec *samples);
int tg_json_write(FILE *fp, const tg_catalog *cat);

#ifdef __cplusplus
}
#endif

#endif
