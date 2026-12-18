# Space Invaders Intel 8080 Emulator

A C17 and SDL2 emulator for the original **Space Invaders** arcade cabinet powered by an **Intel 8080** CPU.

## Features

- Intel 8080 CPU emulation with full flag support (`Z`, `S`, `P`, `CY`, `AC`), `DAA`, canonical PSW packing/unpacking, and `EI`/`DI`/`HLT` handling
- 2 MHz timing model split into half-frames with `RST 1` (mid-screen) and `RST 2` (vblank) interrupts
- Space Invaders memory map with ROM write protection (`0x0000`–`0x1FFF`), work RAM (`0x2000`–`0x23FF`), 1-bit VRAM (`0x2400`–`0x3FFF`), and mirroring (`0x4000`–`0x5FFF`)
- 224×256 portrait display (rotated 90° counter-clockwise from VRAM) rendered at 3× scale (672×768) in monochrome via SDL2
- Arcade I/O ports (`0`–`6`), 16-bit hardware barrel shift register, and edge-triggered sound port state tracking (audio synthesis not yet implemented)

## Project Structure

- `main.c` — SDL2 loop, frame timing, interrupt scheduling, and keyboard input mapping
- `cpu.h` / `cpu.c` — CPU state, memory bus, ROM/test loaders, I/O ports, interrupts, and VRAM rotation
- `opcode.h` / `opcode.c` — Intel 8080 opcode decoder and cycle counts
- `cpuOperations.h` / `cpuOperations.c` — Arithmetic, logical, rotate, stack, and control-flow helpers
- `window.h` / `window.c` — SDL2 window, renderer, and streaming texture management
- `rom/` — Space Invaders ROM files (`invaders.e`, `invaders.f`, `invaders.g`, `invaders.h`, 2 KiB each)
- `tests/` — CPU diagnostic binary (`cpudiag.bin`)

## Requirements

- CMake 3.15+
- A C17-compatible compiler
- SDL2 development libraries

## Build & Run

Configure and build with CMake from the repository root:

```bash
cmake -S . -B build
cmake --build build
```

Run the emulator from the repository root so it can locate `./rom/invaders.*`:

```bash
./build/SpaceInvaders
```

### Running the CPU Diagnostic Test

Build with `ENABLE_TESTING=ON` to run `./tests/cpudiag.bin` headlessly:

```bash
cmake -S . -B build-test -DENABLE_TESTING=ON
cmake --build build-test
./build-test/SpaceInvaders
```

Expected output:

```text
CPU IS OPERATIONAL
```

## Controls

| Action | Key | Arcade Port |
| :--- | :--- | :--- |
| Insert Coin / Credit | `C` | Port 1, bit 0 |
| 1 Player Start | `1` or `Enter` | Port 1, bit 2 |
| 2 Player Start | `2` | Port 1, bit 1 |
| Tilt | `T` | Port 2, bit 2 |
| 1P Move Left | `Left Arrow` or `A` | Port 1, bit 5 |
| 1P Move Right | `Right Arrow` or `D` | Port 1, bit 6 |
| 1P Fire | `Space` | Port 1, bit 4 |
| 2P Move Left | `J` | Port 2, bit 5 |
| 2P Move Right | `L` | Port 2, bit 6 |
| 2P Fire | `W` | Port 2, bit 4 |

Press **`C`** to insert a coin, then **`1`** or **`Enter`** to start a 1-player game.