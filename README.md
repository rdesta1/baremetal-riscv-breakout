# Breakout

A bare-metal Breakout game written in C for the **DTEK-V** RISC-V platform (KTH IS1200 Computer Hardware Engineering).

<!-- TODO: Add a photo or GIF of the game running on the DTEK-V monitor -->
<!-- ![Breakout running on DTEK-V](docs/demo.gif) -->

## Highlights

- **Bare-metal RISC-V (`rv32imzicsr`)**: Built with `-nostdlib -fno-builtin` and a custom linker script (`src/dtekv-script.lds`).
- **Direct VGA rendering (`0x08000000`)**: 320×240 8-bit framebuffer with differential clearing (`prevX`/`prevY`) for flicker-free updates.
- **MMIO input & 2D physics**: Polls hardware switches (`0x4000010`) and button (`0x40000d0`), with angle-based paddle reflection and directional block collision.

## Controls

| Input | Action |
|---|---|
| **Button 1** | Start / Continue / Restart |
| **Switch 0** | Move paddle right |
| **Switch 9** | Move paddle left |

*You start with 3 lives (shown as three white bars on the left).*

## How to Run

### Option A: Browser Emulator (No Hardware Required)

- **Requirements**: RISC-V cross compiler (`riscv32-unknown-elf-gcc`)
- **Steps**:
  ```bash
  cd src
  make
  ```
  Open [dtekv.fritiof.dev](https://dtekv.fritiof.dev/) and load `src/main.bin`.

### Option B: DTEK-V Hardware

- **Requirements**:
  - RISC-V cross compiler (`riscv32-unknown-elf-gcc`), USB/JTAG drivers, and `dtekv-run`
  - DTEK-V board, USB cable, and VGA cable (or a powered **VGA-to-HDMI** converter for HDMI monitors; HDMI-to-VGA will not work)
- **Steps**:
  ```bash
  cd src
  make
  dtekv-run main.bin
  ```

## Project Structure

- **Game (`src/`)**: `main.c`, `game.c/.h` (loop & state), `physics.c/.h` (collisions), `graphics.c/.h` (VGA rendering), `input.c/.h` (MMIO), `constants.h`.
- **Course/Platform Base (`src/`)**: `boot.S`, `dtekv-lib.c/.h`, `dtekv-script.lds`, `softfloat.a`, `Makefile`.
