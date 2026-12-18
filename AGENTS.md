# AGENTS.md

## Project

CMinecraft is a Minecraft clone in C, built as a personal systems-programming learning project.

The goal is **pragmatic, professional C**, not an exercise in bare-bones minimalism. Use the standard library and proven third-party libraries where they earn their keep; write the parts that are the point of the project yourself.

- **Allowed dependencies:** window management, input, GPU access, and OpenGL loading (currently GLFW, GLEW, and libm), plus the test framework (Criterion). Ask before adding anything outside that scope.
- **User-written:** all game logic (world/chunk data, meshing, player movement, physics, interaction, etc.) is written by the user to learn systems programming. Do not take over core gameplay implementation. Explain concepts, propose designs, review code, and scaffold build/tooling; only write gameplay code the user explicitly delegates.
- Rendering/OS integration through libraries is expected — "from scratch" applies to game logic and the rendering pipeline the project is exploring, not to the platform layer or the C runtime.

## Code style and expectations

Follow standard, idiomatic C17 as it would be written on a professional team:

- Prefer clarity and correctness over cleverness or code golf. No gratuitous macros, no reinventing `memcpy`, no global mutable state.
- Use the standard library (`stdint.h`, `stddef.h`, `stdbool.h`, `assert.h`, `<string.h>`, etc.) rather than hand-rolled equivalents.
- Use fixed-width types (`uint32_t`, `int64_t`, `size_t`) where representation matters; plain `int`/`float` are fine otherwise.
- Model ownership explicitly: one clear owner, matching allocation/free, and cleanup on every exit path (including error paths). Check and propagate errors; don't silently ignore return values.
- Keep internal linkage `static`; put public declarations in headers (use `#pragma once`) and keep module boundaries narrow. Avoid exposing struct internals when a handle or accessor is enough.
- Declare variables at their point of use. Initialize them. Avoid undefined behavior (out-of-bounds access, signed overflow, uninitialized reads).
- Favor small, focused functions and modules over premature abstraction. Don't add layers, interfaces, or frameworks "for later".
- Match the existing formatting: 4-space indentation, `snake_case` identifiers, braces on the same line.
- Apply Clean Code principles (small single-purpose functions, intention-revealing names, explicit error handling) with C-specific judgment; goto cleanup for error paths is idiomatic.

## Build

Meson is the primary build; it knows the subdirectories and links GLFW, GLEW, and libm.

```sh
meson setup build
meson compile -C build
meson test -C build
```

The `Makefile` is a thin wrapper around Meson: `make` builds the `cmin` target, `make run` builds and runs it, `make test` builds and runs the suite, and `make clean` removes the build directory. Meson remains the source of truth; keep build settings in `meson.build`, not the Makefile.

- Treat the warning flags in `meson.build` (`warning_level=3` plus `-Wshadow -Wstrict-prototypes -Wmissing-prototypes -Wconversion`) as the canonical baseline. Don't weaken or remove flags to silence warnings; fix the code instead.
- `-Wmissing-prototypes`/`-Wstrict-prototypes` mean non-`static` functions need a prototype (usually in a header). `-Wconversion` requires explicit casts for narrowing/implicit numeric conversions.
- When adding `.c` files, add them to `meson.build`.

## Layout

- `src/main.c` — program entrypoint.
- `src/platform/` — window, input, and OS integration (GLFW).
- `src/renderer/` — OpenGL setup, shaders, meshes.
- `src/game/` — game state, player, camera, world.
- `src/math/` — vectors, matrices, and related math.
- `src/shaders/` — GLSL sources (resolved at runtime; `CMIN_SHADER_DIR` overrides, installed to `share/cminecraft/shaders`).
- `tests/` — unit tests, run with `meson test -C build`.

## Current state

Early scaffolding: `src/main.c` is still Hello World, and most modules (`math/`, `renderer/`, `game/`, `tests/test_math.c`) are empty placeholders. Empty translation units produce `-Wpedantic` warnings and the test binary does not link until a `main` exists — that's expected while scaffolding, not a reason to loosen flags. Build the platform/renderer skeleton out first, then fill in gameplay.
