# CMinecraft
A minecraft clone done from scratch in C to understand and learn systems programming. Personal Learning project

## Build and run

```sh
meson setup build
meson compile -C build
./build/cmin
```

Shaders are loaded from the first existing directory found among:

1. `CMIN_SHADER_DIR` if set (overrides everything else)
2. `shaders/` next to the executable
3. `../share/cminecraft/shaders` relative to the executable (installed layout)
4. `../src/shaders` relative to the executable (in-tree build)
5. `src/shaders` or `shaders` in the current directory

`meson install` installs the shaders under `<prefix>/share/cminecraft/shaders`.
