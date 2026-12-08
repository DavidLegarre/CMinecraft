#include "math/mat4.h"
#include "math/vec3.h"
#include <assert.h>
#include <math.h>

enum { MAT4_DIM = 4 };

const float FOV = 70.0f;
Mat4 mat4_identity(void) {
    Mat4 result = {0};
    result.m[0][0] = 1;
    result.m[1][1] = 1;
    result.m[2][2] = 1;
    result.m[3][3] = 1;
    return result;
}

Mat4 mat4_mul(Mat4 a, Mat4 b) {
    Mat4 result = {0};
    for (int row = 0; row < MAT4_DIM; row++) {
        for (int col = 0; col < MAT4_DIM; col++) {
            float sum = 0;
            for (int k = 0; k < MAT4_DIM; k++) {
                sum += a.m[row][k] * b.m[k][col];
            }
            result.m[row][col] = sum;
        }
    }
    return result;
}

Mat4 mat4_perspective(float fovy_radians, float aspect, float z_near, float z_far) {
    assert(fovy_radians > 0.0f && fovy_radians < 3.14159265f);
    assert(aspect > 0.0f);
    assert(z_near > 0.0f);
    assert(z_far > z_near);

    const float f = 1.0f / tanf(fovy_radians * 0.5f);

    Mat4 result = {0};
    result.m[0][0] = f / aspect;
    result.m[1][1] = f;
    result.m[2][2] = (z_far + z_near) / (z_near - z_far);
    result.m[2][3] = (2.0f * z_far * z_near) / (z_near - z_far);
    result.m[3][2] = -1.0f;
    return result;
}

Mat4 mat4_look_at(Vec3 eye, Vec3 target, Vec3 up) {
    const Vec3 forward = vec3_normalize(vec3_sub(target, eye));
    const Vec3 right = vec3_normalize(vec3_cross(forward, up));
    const Vec3 true_up = vec3_cross(right, forward);

    Mat4 result = {0};
    result.m[0][0] = right.x;
    result.m[0][1] = right.y;
    result.m[0][2] = right.z;
    result.m[0][3] = -vec3_dot(right, forward);

    result.m[1][0] = true_up.x;
    result.m[1][1] = true_up.y;
    result.m[1][2] = true_up.z;
    result.m[1][3] = -vec3_dot(true_up, eye);

    result.m[2][0] = -forward.x;
    result.m[2][1] = -forward.y;
    result.m[2][2] = -forward.z;
    result.m[2][3] = vec3_dot(forward, eye);

    result.m[3][3] = 1.0f;
    return result;
}
