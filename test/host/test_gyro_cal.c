#include <math.h>

#include "gyro_cal.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

static const vec3_t OFFSET = {0.03f, -0.05f, 0.01f};

/* A still gyro's reading: its offset and a little noise. */
static vec3_t still(int i)
{
    const float noise = 0.005f * sinf(2.3f * (float)i);
    return v3_add(OFFSET, v3(noise, -noise, noise));
}

/* Readings of a hat at rest give the offset after GYRO_CAL_SAMPLES. */
static void test_finds_the_offset(void)
{
    gyro_cal_t c;
    gyro_cal_init(&c);
    vec3_t offset = {9.0f, 9.0f, 9.0f};
    for (int i = 0; i < GYRO_CAL_SAMPLES - 1; i++) {
        TEST_ASSERT_FALSE(gyro_cal_feed(&c, still(i), &offset));
    }
    TEST_ASSERT_EQUAL_FLOAT(9.0f, offset.x);
    TEST_ASSERT_TRUE(gyro_cal_feed(&c, still(GYRO_CAL_SAMPLES), &offset));
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, OFFSET.x, offset.x);
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, OFFSET.y, offset.y);
    TEST_ASSERT_FLOAT_WITHIN(1e-3f, OFFSET.z, offset.z);
}

/* A hat that sways never calibrates; put down, it does, and the swaying
 * does not count. */
static void test_waits_for_stillness(void)
{
    gyro_cal_t c;
    gyro_cal_init(&c);
    vec3_t offset;
    for (int i = 0; i < 2000; i++) {
        const vec3_t sway = v3(0.0f, 0.5f * sinf(0.03f * (float)i), 0.0f);
        TEST_ASSERT_FALSE(gyro_cal_feed(&c, v3_add(still(i), sway), &offset));
    }
    int n = 0;
    while (!gyro_cal_feed(&c, still(n), &offset)) {
        TEST_ASSERT_LESS_THAN_INT(2 * GYRO_CAL_SAMPLES, ++n);
    }
    TEST_ASSERT_FLOAT_WITHIN(5e-3f, OFFSET.y, offset.y);
}

/* A steady turn is no offset. */
static void test_rejects_a_steady_turn(void)
{
    gyro_cal_t c;
    gyro_cal_init(&c);
    vec3_t offset;
    for (int i = 0; i < 1000; i++) {
        TEST_ASSERT_FALSE(gyro_cal_feed(&c, v3_add(still(i), v3(0.0f, 0.0f, 0.5f)), &offset));
    }
}

int main(void)
{
    UNITY_BEGIN();
    RUN_TEST(test_finds_the_offset);
    RUN_TEST(test_waits_for_stillness);
    RUN_TEST(test_rejects_a_steady_turn);
    return UNITY_END();
}
