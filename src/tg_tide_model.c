#include "tideglass/tg.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

void tg_model_init(tg_model *model) {
    memset(model, 0, sizeof(*model));
    model->terms = 4;
    model->amplitude[0] = 1.0;
    model->phase[0] = 0.0;
}

int tg_model_fit(tg_model *model, const tg_sample_vec *samples) {
    if (!model || !samples) return TG_ERR;
    tg_model_init(model);
    double sum = 0.0;
    for (size_t i = 0; i < samples->len; ++i) sum += samples->items[i].water_level;
    model->datum = samples->len ? sum / (double)samples->len : 0.0;
    for (size_t k = 0; k < model->terms; ++k) {
        double acc_s = 0.0, acc_c = 0.0;
        double period = 6.0 + (double)k * 3.1;
        for (size_t i = 0; i < samples->len; ++i) {
            double t = (double)(samples->items[i].timestamp % 86400) / 3600.0;
            double a = 6.283185307179586 * t / period;
            acc_s += sin(a) * (samples->items[i].water_level - model->datum);
            acc_c += cos(a) * (samples->items[i].water_level - model->datum);
        }
        model->amplitude[k] = samples->len ? sqrt(acc_s * acc_s + acc_c * acc_c) / (double)samples->len : 0.0;
        model->phase[k] = atan2(acc_s, acc_c);
    }
    return TG_OK;
}

double tg_model_predict(const tg_model *model, double hour) {
    if (!model) return 0.0;
    double v = model->datum + model->drift * hour;
    for (size_t k = 0; k < model->terms && k < 8; ++k) {
        double period = 6.0 + (double)k * 3.1;
        v += model->amplitude[k] * sin(6.283185307179586 * hour / period + model->phase[k]);
    }
    return v;
}

int tg_calibrate_samples(tg_sample_vec *samples, double datum, double scale) {
    if (!samples) return TG_ERR;
    for (size_t i = 0; i < samples->len; ++i) {
        samples->items[i].water_level = (samples->items[i].water_level + datum) * scale;
        samples->items[i].salinity *= (scale > 0.0 ? scale : 1.0);
    }
    return TG_OK;
}

int tg_calibration_from_card(const char *card, double *datum, double *scale) {
    if (!datum || !scale) return TG_ERR;
    *datum = 0.0; *scale = 1.0;
    tg_station st;
    if (tg_parse_station_card(card, &st) == TG_OK) {
        *datum = st.datum;
        *scale = st.exposure == 0.0 ? 1.0 : st.exposure;
    }
    return TG_OK;
}
