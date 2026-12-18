#pragma once

#include <stdbool.h>

#include "math/mat4.h"
#include "renderer/gl.h"
#include "renderer/mesh.h"
#include "renderer/shader.h"

typedef struct {
    Shader shader;
    GLint view_proj_location;
    Mesh mesh;
} Demo;

/* Requires an active GL context: call after window_create. */
bool demo_init(Demo *demo, const char *shader_dir);
void demo_draw(const Demo *demo, Mat4 view_proj);
void demo_destroy(Demo *demo);
