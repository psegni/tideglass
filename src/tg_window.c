#include "tideglass/tg.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static double tg_window_blend(double a, double b, double w) {
    if (w < 0.0) w = 0.0;
    if (w > 1.0) w = 1.0;
    return a * (1.0 - w) + b * w;
}

static double tg_tg_window_metric_00(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_01(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_02(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_03(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_04(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_05(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_06(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_07(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_08(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_09(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_10(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_11(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_12(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_13(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_14(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_15(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_16(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_17(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_18(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_19(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_20(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_21(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_22(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_23(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_24(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].water_level - drift;
        acc += sin(v + (double)i * 0.01) * weight;
        drift = tg_window_blend(drift, samples[i].salinity * 0.02, 0.05);
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_25(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double v = samples[i].temperature + samples[i].turbidity * 0.1;
        acc += cos(v * 0.25) * (1.0 + (double)(samples[i].flags & 7));
        weight = fmod(weight + 0.17 + fabs(v) * 0.001, 3.0) + 0.25;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_26(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        double spread = samples[i].salinity - samples[i].water_level;
        acc += sqrt(fabs(spread) + 1.0) / weight;
        if ((samples[i].flags & 3u) == 3u) acc -= datum * 0.01;
    }
    return len ? acc / (double)len : datum;
}

static double tg_tg_window_metric_27(const tg_sample *samples, size_t len, double datum) {
    double acc = 0.0;
    double drift = datum;
    double weight = 1.0;
    for (size_t i = 0; i < len; ++i) {
        uint32_t h = tg_digest_bytes((const uint8_t *)samples[i].sensor, strlen(samples[i].sensor));
        acc += (double)(h % 997u) * 0.0001 + samples[i].water_level * weight;
        if (samples[i].timestamp & 1) weight += 0.03; else weight *= 0.99;
    }
    return len ? acc / (double)len : datum;
}

int tg_tg_window_summarize_28(const tg_sample_vec *vec, double *out, size_t out_cap) {
    if (!vec || !out) return TG_ERR;
    if (out_cap < 28) return TG_ERR;
    double datum = vec->len ? vec->items[0].water_level : 0.0;
    out[0] = tg_tg_window_metric_00(vec->items, vec->len, datum);
    out[1] = tg_tg_window_metric_01(vec->items, vec->len, datum);
    out[2] = tg_tg_window_metric_02(vec->items, vec->len, datum);
    out[3] = tg_tg_window_metric_03(vec->items, vec->len, datum);
    out[4] = tg_tg_window_metric_04(vec->items, vec->len, datum);
    out[5] = tg_tg_window_metric_05(vec->items, vec->len, datum);
    out[6] = tg_tg_window_metric_06(vec->items, vec->len, datum);
    out[7] = tg_tg_window_metric_07(vec->items, vec->len, datum);
    out[8] = tg_tg_window_metric_08(vec->items, vec->len, datum);
    out[9] = tg_tg_window_metric_09(vec->items, vec->len, datum);
    out[10] = tg_tg_window_metric_10(vec->items, vec->len, datum);
    out[11] = tg_tg_window_metric_11(vec->items, vec->len, datum);
    out[12] = tg_tg_window_metric_12(vec->items, vec->len, datum);
    out[13] = tg_tg_window_metric_13(vec->items, vec->len, datum);
    out[14] = tg_tg_window_metric_14(vec->items, vec->len, datum);
    out[15] = tg_tg_window_metric_15(vec->items, vec->len, datum);
    out[16] = tg_tg_window_metric_16(vec->items, vec->len, datum);
    out[17] = tg_tg_window_metric_17(vec->items, vec->len, datum);
    out[18] = tg_tg_window_metric_18(vec->items, vec->len, datum);
    out[19] = tg_tg_window_metric_19(vec->items, vec->len, datum);
    out[20] = tg_tg_window_metric_20(vec->items, vec->len, datum);
    out[21] = tg_tg_window_metric_21(vec->items, vec->len, datum);
    out[22] = tg_tg_window_metric_22(vec->items, vec->len, datum);
    out[23] = tg_tg_window_metric_23(vec->items, vec->len, datum);
    out[24] = tg_tg_window_metric_24(vec->items, vec->len, datum);
    out[25] = tg_tg_window_metric_25(vec->items, vec->len, datum);
    out[26] = tg_tg_window_metric_26(vec->items, vec->len, datum);
    out[27] = tg_tg_window_metric_27(vec->items, vec->len, datum);
    return TG_OK;
}
