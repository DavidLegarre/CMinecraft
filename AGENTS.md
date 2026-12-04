# AGENTS.md

## Project
CMinecraft is a Minecraft clone in C, built as a personal systems-programming learning project.

- **Allowed dependencies:** libraries for window management and GPU access (e.g. GLFW/SDL, OpenGL/Vulkan). Ask before adding anything outside that scope.
- **User-written:** all game logic (world/chunk data, meshing, player movement, physics, interaction, etc.) is written by the user to learn systems programming. Do not take over core gameplay implementation. Explain concepts, propose designs, review code, and scaffold build/tooling; only write gameplay code the user explicitly delegates.
- Rendering/OS integration through libraries is expected — "from scratch" applies to game logic, not the platform layer.

Current state: a single translation unit, `src/main.c` (Hello World). There are no tests, CI, or external dependencies yet.

## Build
- The `Makefile` currently contains **only** `CC ?= gcc` and `CFLAGS` — it has **no targets**. `make` fails with `make: *** No targets. Stop.` Do not assume a build target exists; either add one or compile directly:
  ```sh
  gcc -std=c17 -Wall -Wextra -Wpedantic -Wshadow -Wstrict-prototypes \
      -Wmissing-prototypes -Wconversion -g -O0 src/main.c -o cmin
  ```
- Treat the `CFLAGS` in the `Makefile` as the canonical warning baseline. Don't weaken or remove flags to silence warnings; fix the code instead.
- `-Wmissing-prototypes`/`-Wstrict-prototypes` mean non-`static` functions need a prototype (usually in a header). `-Wconversion` requires explicit casts for narrowing/implicit numeric conversions.
- When adding `.c` files, also add them to the build (the Makefile has no wildcard/pattern rules yet).

## Layout
- `src/` — all C sources; `src/main.c` is the program entrypoint. Add new modules here and expose them via headers.
