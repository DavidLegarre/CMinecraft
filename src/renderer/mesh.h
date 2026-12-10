#pragma once
#include "math/vec3.h"
#include "renderer/gl.h"
#include <stdbool.h>

typedef struct {
    GLuint vao;
    GLuint vbo;
    GLuint ebo;
    GLsizei index_count;
} Mesh;

typedef struct {
    float x, y, z;
    float nx, ny, nz;
} Vertex;

typedef struct {
    Vec3 normal;
    Vec3 u;
    Vec3 v;
} FaceBasis;

static const FaceBasis face_bases[6] = {
    {.normal = {1, 0, 0}, .u = {0, 1, 0}, .v = {0, 0, 1}},  /* +X */
    {.normal = {-1, 0, 0}, .u = {0, 0, 1}, .v = {0, 1, 0}}, /* -X */
    {.normal = {0, 1, 0}, .u = {0, 0, 1}, .v = {1, 0, 0}},  /* +Y */
    {.normal = {0, -1, 0}, .u = {1, 0, 0}, .v = {0, 0, 1}}, /* -Y */
    {.normal = {0, 0, 1}, .u = {1, 0, 0}, .v = {0, 1, 0}},  /* +Z */
    {.normal = {0, 0, -1}, .u = {0, 1, 0}, .v = {1, 0, 0}}, /* -Z */
};

bool mesh_init_cube(Mesh *mesh);
void mesh_draw(const Mesh *mesh);
void mesh_destroy(Mesh *mesh);
