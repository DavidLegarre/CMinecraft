#pragma once

#include <stdbool.h>

#include "renderer/gl.h"
#include "renderer/shader.h"

typedef struct {
    Shader shader;
    GLuint vao;
    GLuint vbo;
} Demo;

/* Requires an active GL context: call after window_create. */
bool demo_init(Demo *demo);
void demo_draw(const Demo *demo);
void demo_destroy(Demo *demo);