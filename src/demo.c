#include "demo.h"
#include "math/mat4.h"
#include <stdio.h>

bool demo_init(Demo *demo, const char *shader_dir) {
    demo->shader.program = 0;
    demo->mesh = (Mesh){0}; /* demo_destroy stays safe on early failure */

    char vert_path[512];
    char frag_path[512];
    if (snprintf(vert_path, sizeof vert_path, "%s/cube.vert", shader_dir) >=
            (int)sizeof vert_path ||
        snprintf(frag_path, sizeof frag_path, "%s/cube.frag", shader_dir) >=
            (int)sizeof frag_path) {
        fprintf(stderr, "demo: shader path too long\n");
        return false;
    }

    if (!shader_init(&demo->shader, vert_path, frag_path)) {
        return false;
    }

    demo->view_proj_location = glGetUniformLocation(demo->shader.program, "u_view_proj");
    if (demo->view_proj_location < 0) {
        demo_destroy(demo);
        return false;
    }

    if (!mesh_init_cube(&demo->mesh)) {
        demo_destroy(demo);
        return false;
    }
    return true;
}

void demo_draw(const Demo *demo, Mat4 view_proj) {
    shader_use(&demo->shader);
    glUniformMatrix4fv(demo->view_proj_location, 1, GL_TRUE, &view_proj.m[0][0]);
    mesh_draw(&demo->mesh);
}

void demo_destroy(Demo *demo) {
    if (demo == NULL) {
        return;
    }
    mesh_destroy(&demo->mesh);
    shader_destroy(&demo->shader);
}
