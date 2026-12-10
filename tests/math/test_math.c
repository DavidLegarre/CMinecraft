#include <criterion/criterion.h>

#include "math/mat4.h"

Test(mat4_identity, diagonal_is_one_and_rest_is_zero) {
    Mat4 identity = mat4_identity();

    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            float expected = (row == col) ? 1.0f : 0.0f;
            cr_assert_float_eq(identity.m[row][col], expected, 1e-6f,
                               "element [%d][%d]: got %f, expected %f", row, col,
                               identity.m[row][col], expected);
        }
    }
}
