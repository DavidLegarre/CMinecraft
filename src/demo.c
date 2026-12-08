#include "demo.h"
#include "math/mat4.h"

static const float triangle_vertices[] = {
    -0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f,
};

bool demo_init(Demo *demo) {
    demo->shader.program = 0;
    demo->vao = 0;
    demo->vbo = 0;

    if (!shader_init(&demo->shader, SHADER_DIR "/triangle.vert", SHADER_DIR "/triangle.frag")) {
        return false;
    }

    demo->view_proj_location = glGetUniformLocation(demo->shader.program, "u_view_proj");
    if (demo->view_proj_location < 0) {
        demo_destroy(demo);
        return false;
    }

    glGenVertexArrays(1, &demo->vao);
    glGenBuffers(1, &demo->vbo);
    if (demo->vao == 0 || demo->vbo == 0) {
        demo_destroy(demo);
        return false;
    }

    glBindVertexArray(demo->vao);
    glBindBuffer(GL_ARRAY_BUFFER, demo->vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof triangle_vertices, triangle_vertices,
                 GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, (GLsizei)(3 * sizeof(float)), (const void *)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    return true;
}

void demo_draw(const Demo *demo, Mat4 view_proj) {
    shader_use(&demo->shader);
    glUniformMatrix4fv(demo->view_proj_location, 1, GL_TRUE, &view_proj.m[0][0]);
    glBindVertexArray(demo->vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void demo_destroy(Demo *demo) {
    if (demo == NULL) {
        return;
    }
    if (demo->vbo != 0) {
        glDeleteBuffers(1, &demo->vbo);
        demo->vbo = 0;
    }
    if (demo->vao != 0) {
        glDeleteVertexArrays(1, &demo->vao);
        demo->vao = 0;
    }
    shader_destroy(&demo->shader);
}
