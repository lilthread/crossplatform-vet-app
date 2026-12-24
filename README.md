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

```bash
git clone https://github.com/lilthread/crossplatform-vet-app.git
cd crossplatform-vet-app
```

### Option 1: Dev Container
Requires Docker, you may need to allow graphical display access first.
example:

```bash
xhost +SI:localuser:$(id -un)
```

```bash
devcontainer up --workspace-folder .
devcontainer exec --workspace-folder . bash
```

Submodules and vcpkg are set up automatically when the container is created. Then build:

```bash
cmake --preset x64-linux-gcc-debug
cmake --build --preset x64-linux-gcc-debug
```


### Option 2: Local toolchain

Requires CMake 3.30+, Ninja and a C++23 compiler. Set up the submodules and vcpkg once:

```bash
git submodule update --init --recursive
./vcpkg/bootstrap-vcpkg.sh -disableMetrics
```

Then build:

```bash
cmake --preset x64-linux-gcc-debug
cmake --build --preset x64-linux-gcc-debug
```

> Replace the preset with the one for your platform and compiler. Run `cmake --list-presets` to see the available options.

### Android

```bash
cmake --preset x64-linux-android-ndk-release
cmake --build --preset x64-linux-android-ndk-release --target apk-release
```

The APK is written to `artifacts/android/app-release.apk`.

## License

This project is licensed under the [MIT License](LICENSE).
