#include "math/mat4.h"

enum { MAT4_DIM = 4 };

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
