#include "math/mat4.h"
#include <criterion/criterion.h>

static void project(const Mat4 *p, const float in[4], float out[4]) {
    float clip[4];
    for (int row = 0; row < 4; ++row) {
        clip[row] = 0.0f;
        for (int col = 0; col < 4; ++col) {
            clip[row] += p->m[col * 4 + row] * in[col];
        }
    }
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
    float w = 0.0f;
    for (int col = 0; col < 4; ++col) {
        /* row 3 of P is m[11]·z + m[15]·w */
    }
    cr_skip("fill in: multiply row 3 by (0,0,z,1)");
}
