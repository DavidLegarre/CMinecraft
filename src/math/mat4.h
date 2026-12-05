#pragma once
#include "math/vec3.h"

typedef struct {
    float m[4][4];
} Mat4;

Mat4 mat4_identity(void);
Mat4 mat4_mul(Mat4 a, Mat4 b);
Mat4 mat4_addition(Mat4 a, Mat4 b);
Mat4 mat4_perspective(float fovy_radians, float aspect, float z_near, float z_far);
Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up);
