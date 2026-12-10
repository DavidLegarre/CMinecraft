#include "renderer/mesh.h"
#include <stddef.h>
#include <stdint.h>

bool mesh_init_cube(Mesh *mesh) {
    Vertex vertices[24];
    uint32_t indices[36];
    for (size_t face = 0; face < 6; ++face) {
        const FaceBasis basis = face_bases[face];

        /* First corner of the face: n/2 - u/2 - v/2. */
        const Vec3 corner_0 = {
            .x = 0.5f * (basis.normal.x - basis.u.x - basis.v.x),
            .y = 0.5f * (basis.normal.y - basis.u.y - basis.v.y),
            .z = 0.5f * (basis.normal.z - basis.u.z - basis.v.z),
        };
        const Vec3 corners[4] = {
            corner_0,
            vec3_add(corner_0, basis.u),
            vec3_add(vec3_add(corner_0, basis.u), basis.v),
            vec3_add(corner_0, basis.v),
        };

        const size_t vertex_base = face * 4;
        for (size_t i = 0; i < 4; ++i) {
            vertices[vertex_base + i] = (Vertex){
                .x = corners[i].x,
                .y = corners[i].y,
                .z = corners[i].z,
                .nx = basis.normal.x,
                .ny = basis.normal.y,
                .nz = basis.normal.z,
            };
        }

        const size_t index_base = face * 6;
        indices[index_base + 0] = (uint32_t)(vertex_base + 0);
        indices[index_base + 1] = (uint32_t)(vertex_base + 1);
        indices[index_base + 2] = (uint32_t)(vertex_base + 2);
        indices[index_base + 3] = (uint32_t)(vertex_base + 0);
        indices[index_base + 4] = (uint32_t)(vertex_base + 2);
        indices[index_base + 5] = (uint32_t)(vertex_base + 3);
        mesh->index_count = (GLsizei)(sizeof indices / sizeof indices[0]);

        glGenVertexArrays(1, &mesh->vao);
        glGenBuffers(1, &mesh->vbo);
        glGenBuffers(1, &mesh->ebo);
        if (mesh->vao == 0 || mesh->vbo == 0 || mesh->ebo == 0) {
            mesh_destroy(mesh);
            return false;
        }

        glBindVertexArray(mesh->vao);

        glBindBuffer(GL_ARRAY_BUFFER, mesh->vbo);
        glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof vertices, vertices, GL_STATIC_DRAW);

        /* Bound while the VAO is bound: the VAO records this binding. */
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, mesh->ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)sizeof indices, indices, GL_STATIC_DRAW);

        const GLsizei stride = (GLsizei)sizeof(Vertex);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (const void *)offsetof(Vertex, x));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (const void *)offsetof(Vertex, nx));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
    return true;
}

void mesh_draw(const Mesh *mesh) {
    glBindVertexArray(mesh->vao);
    glDrawElements(GL_TRIANGLES, mesh->index_count, GL_UNSIGNED_INT, (const void *)0);
    glBindVertexArray(0);
}

void mesh_destroy(Mesh *mesh) {
    if (mesh == NULL) {
        return;
    }
    if (mesh->ebo != 0) {
        glDeleteBuffers(1, &mesh->ebo);
        mesh->ebo = 0;
    }
    if (mesh->vbo != 0) {
        glDeleteBuffers(1, &mesh->vbo);
        mesh->vbo = 0;
    }
    if (mesh->vao != 0) {
        glDeleteVertexArrays(1, &mesh->vao);
        mesh->vao = 0;
    }
    mesh->index_count = 0;
}
