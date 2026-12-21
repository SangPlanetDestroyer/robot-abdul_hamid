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
