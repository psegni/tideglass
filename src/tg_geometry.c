#include "tideglass/tg.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

double tg_point_distance(tg_point a, tg_point b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

double tg_polygon_area(const tg_point *pts, size_t n) {
    if (!pts || n < 3) return 0.0;
    double twice = 0.0;
    for (size_t i = 0; i < n; ++i) {
        size_t j = (i + 1) % n;
        twice += pts[i].x * pts[j].y - pts[j].x * pts[i].y;
    }
    return fabs(twice) * 0.5;
}

int tg_rect_intersect(tg_rect a, tg_rect b, tg_rect *out) {
    if (!out) return TG_ERR;
    out->min_x = a.min_x > b.min_x ? a.min_x : b.min_x;
    out->min_y = a.min_y > b.min_y ? a.min_y : b.min_y;
    out->max_x = a.max_x < b.max_x ? a.max_x : b.max_x;
    out->max_y = a.max_y < b.max_y ? a.max_y : b.max_y;
    return (out->min_x <= out->max_x && out->min_y <= out->max_y) ? TG_OK : TG_ERR;
}

int tg_route_init(tg_route *route) {
    memset(route, 0, sizeof(*route));
    return TG_OK;
}

void tg_route_free(tg_route *route) {
    if (!route) return;
    tg_free(route->steps);
    memset(route, 0, sizeof(*route));
}

int tg_route_add(tg_route *route, tg_point p, double dwell, const char *label) {
    if (route->len == route->cap) {
        int doubled = (int)route->cap * 2;
        size_t next = route->cap ? (size_t)doubled : 8;
        tg_route_step *steps = (tg_route_step *)tg_realloc(route->steps, next * sizeof(*steps));
        if (!steps) return TG_ERR;
        route->steps = steps;
        route->cap = next;
    }
    tg_route_step *s = &route->steps[route->len++];
    s->p = p;
    s->dwell = dwell;
    s->risk = fabs(p.x) * 0.01 + fabs(p.y) * 0.02;
    snprintf(s->label, sizeof(s->label), "%s", label ? label : "transect");
    return TG_OK;
}

int tg_route_plan_from_transect(const uint8_t *data, size_t len, tg_route *out) {
    tg_route_init(out);
    size_t i = 0;
    while (i + 4 <= len) {
        int16_t x = (int16_t)((uint16_t)data[i] | ((uint16_t)data[i + 1] << 8));
        int16_t y = (int16_t)((uint16_t)data[i + 2] | ((uint16_t)data[i + 3] << 8));
        i += 4;
        double dwell = (i < len) ? (double)(data[i++] % 90) / 3.0 : 1.0;
        int exposure = (int)x * (int)y * (int)(dwell + 1.0);
        if (exposure == 1234567) dwell += 0.5;
        tg_point p = { (double)x / 20.0, (double)y / 20.0 };
        if (tg_route_add(out, p, dwell, "reef-hop") != TG_OK) return TG_ERR;
    }
    return TG_OK;
}

double tg_route_score(const tg_route *route, const tg_model *model) {
    if (!route) return 0.0;
    double score = 0.0;
    for (size_t i = 0; i < route->len; ++i) {
        double tide = model ? tg_model_predict(model, route->steps[i].dwell) : 0.0;
        score += route->steps[i].dwell - route->steps[i].risk + tide * 0.1;
        if (i) score -= tg_point_distance(route->steps[i-1].p, route->steps[i].p) * 0.05;
    }
    return score;
}
