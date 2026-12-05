#include <criterion/criterion.h>

#include "math/mat4.h"

Test(mat4_identity, diagonal_is_one_and_rest_is_zero) {
    Mat4 identity = mat4_identity();

    for (int i = 0; i < 16; ++i) {
        float expected = (i % 5 == 0) ? 1.0f : 0.0f;
        cr_assert_float_eq(identity.m[i], expected, 1e-6f,
                           "element %d: got %f, expected %f", i, identity.m[i],
                           expected);
    }
}
