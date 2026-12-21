/*
 * Simulasi loop kendali kecepatan motor DC orde-1:
 *   tau * dw/dt = -w + K * u
 * Setpoint dinaikkan ke nilai yang tidak bisa dicapai lalu diturunkan,
 * sehingga efek integrator windup terlihat pada keluaran CSV.
 */
#include <stdio.h>
#include "config.h"
#include "pid.h"

#define MOTOR_K    10.0f  /* rad/s per satuan duty */
#define MOTOR_TAU  0.20f  /* konstanta waktu (s)   */

int main(void)
{
    pid_ctrl_t pid;
    float w = 0.0f;
    int k;

    pid_init(&pid, PID_KP, PID_KI, PID_KD);
    pid_set_limits(&pid, PWM_MIN, PWM_MAX);

    printf("t,setpoint,speed,u,integral\n");
    for (k = 0; k <= 400; k++) {
        float t = k * CTRL_DT;
        float sp = (t < 2.0f) ? 15.0f : 5.0f; /* 15 rad/s > kecepatan maks 10 rad/s */
        float u = pid_update(&pid, sp, w, CTRL_DT);
        w += CTRL_DT * (-w + MOTOR_K * u) / MOTOR_TAU;
        printf("%.2f,%.2f,%.3f,%.3f,%.3f\n", t, sp, w, u, pid.integral);
    }
    return 0;
}
