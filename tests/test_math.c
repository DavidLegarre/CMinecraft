#include "math/mat4.h"

#include <assert.h>

int main(void) {
    Mat4 identity = mat4_identity();

    for (int i = 0; i < 16; ++i) {
        float expected = (i % 5 == 0) ? 1.0f : 0.0f;
        assert(identity.m[i] == expected);
    }

    return 0;
}

Mat4 mat4_mul(Mat4 a, Mat4 b) {
    
}
