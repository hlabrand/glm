# GLM for Sega Dreamcast (`GLM_FORCE_SH4ZAM`)

This fork of [OpenGL Mathematics (GLM) 1.1.0](https://github.com/g-truc/glm) adds a hardware-accelerated Hitachi SH-4 FPU backend (`GLM_FORCE_SH4ZAM`) for the Sega Dreamcast powered by [SH4ZAM](https://github.com/gyrovorbis/sh4zam) (`>= 0.11.0`), along with 32-bit SuperH Newlib compatibility fixes for KallistiOS.

---

## Requirements

- **KallistiOS (`v2.2.3+` / `v2.3.0+`)** with `sh-elf-g++` (`-m4-single` or `-m4-single-only`, C++17 recommended)
- **[SH4ZAM](https://github.com/gyrovorbis/sh4zam) (`>= 0.11.0`)** installed in `${KOS_SYSROOT}` via `kos-ports/sh4zam` (or built natively with `SHZ_BACKEND=SW` for host unit testing)

---

## Installation & Usage on KallistiOS

### Install via `kos-ports`

```bash
source /opt/toolchains/dc/kos/environ.sh
make -C /opt/toolchains/dc/kos-ports glm
