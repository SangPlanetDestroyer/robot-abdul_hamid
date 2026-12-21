/* Unit test PID yang dijalankan di PC (native), tanpa mikrokontroler. */
#include <math.h>
#include <stdio.h>
#include "pid.h"

static int failures = 0;

#define ASSERT_NEAR(expected, actual, tol)                                   \
    do {                                                                     \
        float e_ = (expected), a_ = (actual);                                \
        if (fabsf(e_ - a_) > (tol)) {                                        \
            printf("  GAGAL %s:%d: diharapkan %f, didapat %f\n",             \
                   __FILE__, __LINE__, e_, a_);                              \
            failures++;                                                      \
        }                                                                    \
    } while (0)

#define RUN(test) do { printf("[ RUN ] %s\n", #test); test(); } while (0)

static void test_proporsional_saja(void)
{
    pid_ctrl_t pid;
    pid_init(&pid, 0.5f, 0.0f, 0.0f);
    ASSERT_NEAR(0.25f, pid_update(&pid, 1.0f, 0.5f, 0.01f), 1e-6f);
}

static void test_integral_akumulasi(void)
{
    pid_ctrl_t pid;
    pid_init(&pid, 0.0f, 1.0f, 0.0f);
    pid_update(&pid, 1.0f, 0.0f, 0.1f);
    ASSERT_NEAR(0.2f, pid_update(&pid, 1.0f, 0.0f, 0.1f), 1e-6f);
}

static void test_keluaran_tersaturasi(void)
{
    pid_ctrl_t pid;
    pid_init(&pid, 10.0f, 0.0f, 0.0f);
    pid_set_limits(&pid, -1.0f, 1.0f);
    ASSERT_NEAR(1.0f, pid_update(&pid, 5.0f, 0.0f, 0.01f), 1e-6f);
    ASSERT_NEAR(-1.0f, pid_update(&pid, -5.0f, 0.0f, 0.01f), 1e-6f);
}

static void test_reset(void)
{
    pid_ctrl_t pid;
    pid_init(&pid, 0.0f, 1.0f, 0.0f);
    pid_update(&pid, 1.0f, 0.0f, 0.5f);
    pid_reset(&pid);
    ASSERT_NEAR(0.0f, pid.integral, 1e-6f);
}

static void test_anti_windup_integral_tidak_membesar(void)
{
    pid_ctrl_t pid;
    int i;
    pid_init(&pid, 1.0f, 1.0f, 0.0f);
    pid_set_limits(&pid, -1.0f, 1.0f);
    /* galat besar terus-menerus: aktuator mentok di batas atas */
    for (i = 0; i < 1000; i++) {
        pid_update(&pid, 10.0f, 0.0f, 0.01f);
    }
    /* tanpa anti-windup integral = 10 * 0.01 * 1000 = 100 */
    if (pid.integral > 1.0f) {
        printf("  GAGAL: integral windup = %f\n", pid.integral);
        failures++;
    }
}

static void test_anti_windup_pulih_cepat(void)
{
    pid_ctrl_t pid;
    int i;
    pid_init(&pid, 1.0f, 1.0f, 0.0f);
    pid_set_limits(&pid, -1.0f, 1.0f);
    for (i = 0; i < 1000; i++) {
        pid_update(&pid, 10.0f, 0.0f, 0.01f);
    }
    /* setpoint tercapai: keluaran harus segera turun dari saturasi */
    if (pid_update(&pid, 0.0f, 0.0f, 0.01f) >= 1.0f) {
        printf("  GAGAL: keluaran masih tersaturasi setelah galat nol\n");
        failures++;
    }
}

int main(void)
{
    RUN(test_proporsional_saja);
    RUN(test_integral_akumulasi);
    RUN(test_keluaran_tersaturasi);
    RUN(test_reset);
    RUN(test_anti_windup_integral_tidak_membesar);
    RUN(test_anti_windup_pulih_cepat);

    if (failures) {
        printf("%d assertion GAGAL\n", failures);
        return 1;
    }
    printf("Semua test LULUS\n");
    return 0;
}
