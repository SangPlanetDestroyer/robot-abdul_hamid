# Changelog

Format mengikuti [Keep a Changelog](https://keepachangelog.com) dan [SemVer](https://semver.org).

## [0.1.0] - 2026-12-21

Rilis awal pengendali kecepatan motor berbasis PID.

### Ditambahkan
- Struktur monorepo robot (hardware, firmware, ros2_ws, docker, docs, CI).
- Modul PID diskrit (`firmware/src/pid.c`) dengan saturasi keluaran sesuai batas PWM.
- Anti-windup *clamping* pada integrator: integral berhenti terakumulasi saat aktuator tersaturasi.
- Simulasi motor DC orde-1 (`make -C firmware sim`).
- Unit test PID dan pipeline CI GitHub Actions (`robot-ci`).

### Parameter
- Kp = 1.2, Ki = 4.0, Kd = 0.0, PWM ±1.0, dt = 10 ms.
