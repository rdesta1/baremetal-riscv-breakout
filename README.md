# Breakout

A bare-metal Breakout game implemented in C for the **DTEK-V** RISC-V platform as part of the KTH IS1200 Computer Hardware Engineering course.

<!-- TODO: Add a photo or GIF of the game running on the DTEK-V monitor -->
<!-- ![Breakout running on DTEK-V](docs/demo.gif) -->

## Technical Highlights

- **Bare-metal RISC-V (`rv32imzicsr`)**: Compiled with `-nostdlib -fno-builtin` and linked directly with a custom linker script (`dtekv-script.lds`).
- **Direct VGA framebuffer rendering**: Writes 8-bit color values directly to memory-mapped VGA memory (`0x08000000`) at 320×240 resolution, using differential clearing (`prevX`/`prevY`) for the ball and paddle to minimize per-frame writes.
- **Memory-mapped I/O (MMIO)**: Polls hardware switches (`0x4000010`) for paddle movement and push-button input (`0x40000d0`) for game start/restart.
- **2D collision & physics**: Handles paddle-angle reflection, wall/roof bounces, and per-block directional collision detection with `softfloat.a`.

## Project Structure

### Game Implementation (`src/`)

| File | Responsibility |
|---|---|
| `src/main.c` | Program entry point. |
| `src/game.c` / `src/game.h` | Game state, initialization, game loop, and updates. |
| `src/physics.c` / `src/physics.h` | Paddle, wall, roof, and block collision handling. |
| `src/graphics.c` / `src/graphics.h` | Drawing pixels, shapes, and game objects to VGA memory. |
| `src/input.c` / `src/input.h` | Button and switch input using memory-mapped hardware. |
| `src/constants.h` | Screen, field, object, and color constants. |

### Platform & Toolchain Support

- `src/boot.S`, `src/dtekv-lib.c`, `src/dtekv-lib.h`, `src/dtekv-script.lds`, and `src/softfloat.a` are provided by the KTH IS1200 DTEK-V course environment for startup, low-level hardware support, linking, and software floating-point arithmetic.
- `src/Makefile` configures the `riscv32-unknown-elf-` cross-compilation build.

## Main Game Loop

The game starts in `main()` and enters `runGame()`.

```text
main()
  └── runGame()
        ├── startGame()
        │     ├── Initialize game state
        │     ├── Draw the field and game objects
        │     └── Wait for button press
        └── while the game is active
              ├── updateGame()
              │     ├── Update paddle from switches
              │     ├── Move ball and handle collisions
              │     ├── Handle lost balls and resets
              │     └── Update score, lives, and win state
              ├── drawGame()
              └── delay()
```

## Controls & Gameplay

- **Lives**: The game starts with 3 lives, represented by three white bars on the left.
- **Start / Continue / Restart**: Press **Button 1**.
- **Move Paddle Right**: Turn **Switch 0** on.
- **Move Paddle Left**: Turn **Switch 9** on.

## How to Run

### Option A: Browser Emulator (No Hardware Required)

1. Install a RISC-V cross compiler (`riscv32-unknown-elf-gcc`).
2. Compile the project from `src/`:

   ```bash
   cd src
   make
   ```

   This generates `src/main.bin`.
3. Open [dtekv.fritiof.dev](https://dtekv.fritiof.dev/) and load `src/main.bin` to play in the browser.

### Option B: DTEK-V Hardware

#### Prerequisites

- RISC-V cross compiler (`riscv32-unknown-elf-gcc`)
- USB/JTAG drivers
- DTEK-V toolchain (`dtekv-run`)

#### Hardware Setup

1. Connect the DTEK-V board to a monitor using a VGA cable.
2. If your monitor only has HDMI, use a **VGA-to-HDMI converter** (HDMI-to-VGA converters do not work; VGA-to-HDMI converters also require USB power).
3. Connect the DTEK-V board to your PC using a USB cable.

#### Build & Upload

1. Open a terminal in `src/` (the folder containing `Makefile`) and compile:

   ```bash
   cd src
   make
   ```

2. Upload and start the program on the DTEK-V board:

   ```bash
   dtekv-run main.bin
   ```

The Breakout game should now appear on the connected monitor.
