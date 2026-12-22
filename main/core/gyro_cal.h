/* Gyro calibration: finds the gyro's zero-rate offset while the hat is
 * still.
 *
 * It watches GYRO_CAL_SAMPLES readings in a row. If they stay within
 * GYRO_CAL_SPREAD of each other on every axis, and their mean is small
 * enough to be an offset rather than a steady turn, that mean is the
 * offset. A reading that strays starts the count again, so a hat that
 * moves is never taken for one at rest. */
#pragma once

#include <stdbool.h>

#include "vec3.h"

/* Readings in a row that have to agree: 0.4 s at 250 Hz. */
#define GYRO_CAL_SAMPLES 100
/* Most they may differ on an axis, in rad/s (about 3 deg/s); the gyro's
 * own noise is a fraction of it. */
#define GYRO_CAL_SPREAD 0.05f
/* Largest offset believed on an axis, in rad/s (about 10 deg/s); the
 * MPU-6500 is specified to 5 deg/s at room temperature. */
#define GYRO_CAL_MAX_OFFSET 0.17f

typedef struct {
    vec3_t lo, hi, sum;
    int n;
} gyro_cal_t;

void gyro_cal_init(gyro_cal_t *c);

/* Feed one raw reading in rad/s. True once the hat has been still long
 * enough; `offset` then holds the gyro's zero-rate offset. */
bool gyro_cal_feed(gyro_cal_t *c, vec3_t gyro, vec3_t *offset);
