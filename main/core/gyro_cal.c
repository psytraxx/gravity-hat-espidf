#include "gyro_cal.h"

void gyro_cal_init(gyro_cal_t *c)
{
    *c = (gyro_cal_t){0};
}

/* Whether every axis of `v` lies within `limit` of zero. */
static bool within(vec3_t v, float limit)
{
    return fabsf(v.x) <= limit && fabsf(v.y) <= limit && fabsf(v.z) <= limit;
}

bool gyro_cal_feed(gyro_cal_t *c, vec3_t gyro, vec3_t *offset)
{
    if (c->n > 0) {
        c->lo = v3(fminf(c->lo.x, gyro.x), fminf(c->lo.y, gyro.y), fminf(c->lo.z, gyro.z));
        c->hi = v3(fmaxf(c->hi.x, gyro.x), fmaxf(c->hi.y, gyro.y), fmaxf(c->hi.z, gyro.z));
        if (!within(v3_sub(c->hi, c->lo), GYRO_CAL_SPREAD)) {
            c->n = 0;
        }
    }
    if (c->n == 0) {
        *c = (gyro_cal_t){.lo = gyro, .hi = gyro};
    }
    c->sum = v3_add(c->sum, gyro);
    if (++c->n < GYRO_CAL_SAMPLES) {
        return false;
    }
    const vec3_t mean = v3_scale(c->sum, 1.0f / (float)c->n);
    c->n = 0;
    if (!within(mean, GYRO_CAL_MAX_OFFSET)) {
        return false; /* a steady turn */
    }
    *offset = mean;
    return true;
}
