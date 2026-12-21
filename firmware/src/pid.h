#ifndef PID_H
#define PID_H

/* Pengendali PID diskrit sederhana untuk kendali kecepatan motor. */
typedef struct {
    float kp;          /* penguatan proporsional */
    float ki;          /* penguatan integral     */
    float kd;          /* penguatan derivatif    */
    float out_min;     /* batas bawah keluaran (mis. -PWM maks) */
    float out_max;     /* batas atas keluaran  (mis. +PWM maks) */
    float integral;    /* akumulasi galat        */
    float prev_error;  /* galat langkah sebelumnya */
} pid_ctrl_t;

void  pid_init(pid_ctrl_t *pid, float kp, float ki, float kd);
void  pid_set_limits(pid_ctrl_t *pid, float out_min, float out_max);
void  pid_reset(pid_ctrl_t *pid);
float pid_update(pid_ctrl_t *pid, float setpoint, float measurement, float dt);

#endif /* PID_H */
