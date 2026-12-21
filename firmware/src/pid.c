#include "pid.h"

void pid_init(pid_t *pid, float kp, float ki, float kd)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid_reset(pid);
}

void pid_reset(pid_t *pid)
{
    pid->integral = 0.0f;
    pid->prev_error = 0.0f;
}

float pid_update(pid_t *pid, float setpoint, float measurement, float dt)
{
    float error = setpoint - measurement;
    float derivative = 0.0f;

    pid->integral += error * dt;
    if (dt > 0.0f) {
        derivative = (error - pid->prev_error) / dt;
    }
    pid->prev_error = error;

    return pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;
}
