# Bare-Metal RISC-V Breakout (DTEK-V)

A bare-metal Breakout / Brick Breaker game written in C for the **DTEK-V RISC-V** (`rv32imzicsr`) platform, built without `libc` (`-nostdlib`) and rendering directly to a 320×240 8-bit VGA framebuffer via memory-mapped I/O.

<!-- TODO: Add a photo or GIF of the game running on a VGA monitor -->

## Features

- **Bare-metal C & RISC-V assembly:** Runs directly on the DTEK-V board with no OS or standard C library.
- **Memory-mapped VGA graphics (`0x08000000`):** 320×240 8-bit color framebuffer with dirty-rectangle clearing for flicker-free ball and paddle updates.
- **Memory-mapped GPIO input:** Polls hardware button (`0x40000d0`) and slide switches (`0x4000010`).
- **Gameplay:** 6×18 block grid (108 blocks), angle-based paddle deflection, 3 lives (displayed as white bars on the left), and win (`W`) / game-over (`L`) screens.

## Controls

| Input | Action |
| :--- | :--- |
| **Button 1** | Start / Continue / Restart |
| **Switch 0 (ON)** | Move paddle right |
| **Switch 9 (ON)** | Move paddle left |

## Prerequisites

- RISC-V cross-compiler (`riscv32-unknown-elf-gcc`, `ld`, `objcopy`, `objdump`)
- USB/JTAG drivers
- DTEK-V toolchain (`dtekv-run`)

## Build & Run

1. Connect the DTEK-V board to your PC via USB and to a monitor via VGA.
2. Build the binary from the `src/` directory:
   ```bash
   cd src
   make
   ```
3. Upload and run on the DTEK-V board:
   ```bash
   dtekv-run main.bin
   ```

## Project Structure

### Game Implementation
- `src/main.c` — Entry point (`main` and interrupt stub)
- `src/game.c` / `src/game.h` — Game loop, state management, and entity updates
- `src/physics.c` / `src/physics.h` — Ball-paddle, ball-wall/roof, and ball-block collision detection
- `src/graphics.c` / `src/graphics.h` — VGA framebuffer primitives, entity rendering, and dirty-rectangle clearing
- `src/input.c` / `src/input.h` — Memory-mapped button and switch drivers
- `src/constants.h` — Screen, playfield, block, paddle, ball, and color constants

### Platform & Course Support Files
- `src/boot.S` — RISC-V startup, vector/ISR setup, and stack initialization
- `src/dtekv-script.lds` — Linker script
- `src/dtekv-lib.c` / `src/dtekv-lib.h` — JTAG UART printing and exception handler
- `src/softfloat.a` — Software floating-point library for `rv32im`
- `src/Makefile` — Cross-compilation build rules
- `src/COPYING` — BSD 3-Clause license for the DTEK-V course base
