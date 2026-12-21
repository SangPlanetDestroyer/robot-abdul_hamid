# robot-abdul_hamid

Monorepo latihan praktikum *Version Control & CI/CD untuk Robotika*.

```
robot-abdul_hamid/
├── hardware/                  # skematik KiCad, BOM, tautan CAD
├── firmware/                  # low level: kendali PID (C)
├── ros2_ws/src/
│   ├── robot_description/     # URDF/Xacro, mesh (LFS)
│   ├── robot_control/         # ros2_control, hardware interface
│   ├── robot_navigation/      # Nav2, SLAM
│   └── robot_perception/      # deteksi objek, AI
├── docker/                    # lingkungan build yang reproducible
├── docs/                      # arsitektur, ADR, panduan
└── .github/workflows/         # definisi pipeline CI/CD
```

## Firmware: kendali PID kecepatan motor

| Berkas | Isi |
|---|---|
| `firmware/src/pid.[ch]` | pengendali PID diskrit dengan saturasi keluaran |
| `firmware/src/config.h` | parameter hasil tuning (Kp, Ki, Kd, batas PWM, dt) |
| `firmware/src/sim_motor.c` | simulasi motor DC orde-1 untuk melihat respon |
| `firmware/test/test_pid.c` | unit test yang dijalankan di PC |

### Build & test

```bash
make -C firmware test   # menjalankan unit test
make -C firmware sim    # menghasilkan firmware/build/sim.csv
```

## Konvensi

- Pesan commit mengikuti [Conventional Commits](https://www.conventionalcommits.org):
  `tipe(lingkup): deskripsi`, lingkup = lapisan sistem (`fw`, `ctrl`, `nav`, `perception`).
- Branch fitur: `feature/<nama>`; perubahan ke `main` hanya lewat Pull Request.
- Versi rilis mengikuti SemVer `MAJOR.MINOR.PATCH`.
