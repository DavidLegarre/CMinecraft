#pragma once
#include "renderer/gl.h"
#include <stdbool.h>

typedef struct {
    GLuint program;
} Shader;

bool shader_init(Shader *shader, const char *vert_path, const char *frag_path);
void shader_destroy(Shader *shader);
void shader_use(const Shader *shader);
