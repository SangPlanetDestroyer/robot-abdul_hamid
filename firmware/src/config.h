#ifndef CONFIG_H
#define CONFIG_H

/* Parameter kendali kecepatan motor (hasil tuning). */
#define PID_KP        1.2f
#define PID_KI        4.0f
#define PID_KD        0.0f
#define PWM_MIN      -1.0f   /* duty cycle -100% */
#define PWM_MAX       1.0f   /* duty cycle +100% */
#define CTRL_DT       0.01f  /* periode loop kendali 100 Hz */

#endif /* CONFIG_H */
