![C++](https://img.shields.io/badge/C%2B%2B-23-blue)
![CMake](https://img.shields.io/badge/CMake-3.30+-064F8C)
![SDL3](https://img.shields.io/badge/SDL-3-000000)
![License](https://img.shields.io/badge/License-MIT-green)
# Veterinary Clinic Management System

A cross-platform veterinary clinic management application built with modern C++.

Designed to help veterinary clinics manage patients, appointments, and medical records through a simple and intuitive interface.

![image](./example.png)

## Features

- **Patient Management** — Register, update, search, and manage animal patients.
- **Appointment Management** — Schedule and manage veterinary appointments.
- **Medical Records** — Keep track of patient medical history and clinical information.
- **Dashboard** — Get an overview of clinic activity and important information.
- **Local Database** — Persistent data storage using SQLite.
- **Cross-platform** — Designed to support multiple platforms.

## Building

Clone the repository:

```bash
git clone https://github.com/lilthread/crossplatform-vet-app.git
cd crossplatform-vet-app
```

Initialize the repository dependencies:

```bash
git submodule update --init --recursive
```

Configure the project using one of the available CMake presets:

```bash
cmake --preset x64-linux-gcc-debug
```

Build:

```bash
cmake --build --preset x64-linux-gcc-debug
```

> Replace the preset with the appropriate configuration for your platform and compiler.

## License

This project is licensed under the [MIT License](LICENSE).
