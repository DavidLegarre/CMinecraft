#include "math/mat4.h"
#include <criterion/criterion.h>

static void multiply(const Mat4 *matrix, const float in[4], float out[4]) {
    for (int row = 0; row < 4; ++row) {
        out[row] = 0.0f;
        for (int col = 0; col < 4; ++col) {
            out[row] += matrix->m[row][col] * in[col];
        }
    }
}

static void project(const Mat4 *p, const float in[4], float out[4]) {
    float clip[4];
    multiply(p, in, clip);
    for (int i = 0; i < 4; ++i) {
        out[i] = clip[i] / clip[3]; /* perspective divide */
    }
}

Test(mat4_perspective, near_plane_maps_to_minus_one) {
    Mat4 p = mat4_perspective(1.5707963f, 1.0f, 0.1f, 100.0f);
    const float in[4] = {0.0f, 0.0f, -0.1f, 1.0f};
    float out[4];
    project(&p, in, out);
    cr_assert_float_eq(out[2], -1.0f, 1e-4f);
}

Test(mat4_perspective, far_plane_maps_to_plus_one) {
    Mat4 p = mat4_perspective(1.5707963f, 1.0f, 0.1f, 100.0f);
    const float in[4] = {0.0f, 0.0f, -100.0f, 1.0f};
    float out[4];
    project(&p, in, out);
    cr_assert_float_eq(out[2], 1.0f, 1e-4f);
}

Test(mat4_perspective, w_clip_is_negated_z) {
    /* clip.w must equal -z_eye — verify without dividing */
    Mat4 p = mat4_perspective(1.5707963f, 1.0f, 0.1f, 100.0f);
    const float z = -5.0f;
    const float in[4] = {0.0f, 0.0f, z, 1.0f};
    float clip[4];

    multiply(&p, in, clip);

    cr_assert_float_eq(clip[3], -z, 1e-5f, "w clip: got %f, expected %f", clip[3], -z);
}
