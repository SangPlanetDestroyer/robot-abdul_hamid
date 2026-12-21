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
    float output;

    pid->integral += error * dt;
    if (dt > 0.0f) {
        derivative = (error - pid->prev_error) / dt;
    }
    pid->prev_error = error;

    output = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
    return clampf(output, pid->out_min, pid->out_max);
}
