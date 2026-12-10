#include "demo.h"
#include "math/mat4.h"

bool demo_init(Demo *demo) {
    demo->shader.program = 0;
    demo->mesh = (Mesh){0}; /* demo_destroy stays safe on early failure */

    if (!shader_init(&demo->shader, SHADER_DIR "/cube.vert", SHADER_DIR "/cube.frag")) {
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
