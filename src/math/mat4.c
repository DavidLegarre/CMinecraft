#include "math/mat4.h"
#include <assert.h>
#include <math.h>

enum { MAT4_DIM = 4 };

const float FOV = 70.0f;
Mat4 mat4_identity(void) {
    return (Mat4){
        .m =
            {
                1.0f,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
            },
    };
}

Mat4 mat4_addition(Mat4 a, Mat4 b) {
    Mat4 result = {0};
    for (int col = 0; col < MAT4_DIM; ++col) {
        for (int row = 0; row < MAT4_DIM; ++row) {
            int idx = col * MAT4_DIM + row;
            result.m[idx] = a.m[idx] + b.m[idx];
        }
    }
    return result;
}

Mat4 mat4_mul(Mat4 a, Mat4 b) {
    Mat4 result = {0};
    for (int col = 0; col < MAT4_DIM; ++col) {
        for (int row = 0; row < MAT4_DIM; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < MAT4_DIM; ++k) {
                sum += a.m[k * MAT4_DIM + row] * b.m[col * MAT4_DIM + k];
            }
            result.m[col * MAT4_DIM + row] = sum;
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
    result.m[0] = f / aspect;
    result.m[5] = f;
    result.m[10] = (z_far + z_near) / (z_near - z_far);
    result.m[11] = -1.0f;
    result.m[14] = (2.0f * z_far * z_near) / (z_near - z_far);
    return result;
}
