#include "pid.h"

static float clampf(float x, float lo, float hi)
{
    if (x > hi) return hi;
    if (x < lo) return lo;
    return x;
}

void pid_init(pid_ctrl_t *pid, float kp, float ki, float kd)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->out_min = -1.0f;
    pid->out_max = 1.0f;
    pid_reset(pid);
}

void pid_set_limits(pid_ctrl_t *pid, float out_min, float out_max)
{
    pid->out_min = out_min;
    pid->out_max = out_max;
}

void pid_reset(pid_ctrl_t *pid)
{
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
}

float pid_update(pid_ctrl_t *pid, float setpoint, float measurement, float dt)
{
    float error = setpoint - measurement;
    float derivative = 0.0f;
    float candidate_integral = pid->integral + error * dt;
    float unsat, output;

    if (dt > 0.0f) {
        derivative = (error - pid->prev_error) / dt;
    }
    pid->prev_error = error;

    unsat = pid->kp * error + pid->ki * candidate_integral + pid->kd * derivative;
    output = clampf(unsat, pid->out_min, pid->out_max);

    /*
     * Anti-windup (conditional integration / clamping):
     * integrator hanya diperbarui bila keluaran tidak tersaturasi, atau bila
     * galat justru membawa keluaran keluar dari saturasi. Tanpa ini integral
     * terus membesar saat aktuator mentok sehingga terjadi overshoot besar.
     */
    if (unsat == output ||
        (unsat > pid->out_max && error < 0.0f) ||
        (unsat < pid->out_min && error > 0.0f)) {
        pid->integral = candidate_integral;
    }

    return output;
}
