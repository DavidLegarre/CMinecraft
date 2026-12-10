#include <criterion/criterion.h>

#include "math/mat4.h"

#include <math.h>
#include <stdbool.h>

#define EPSILON 1e-6f

static Mat4 translation(float x, float y, float z) {
    Mat4 m = mat4_identity();
    m.m[0][3] = x;
    m.m[1][3] = y;
    m.m[2][3] = z;
    return m;
}

static Mat4 scaling(float factor) {
    Mat4 m = mat4_identity();
    m.m[0][0] = factor;
    m.m[1][1] = factor;
    m.m[2][2] = factor;
    return m;
}

static Mat4 rotation_z_90(void) {
    Mat4 m = mat4_identity();
    m.m[0][0] = 0.0f;
    m.m[0][1] = -1.0f;
    m.m[1][0] = 1.0f;
    m.m[1][1] = 0.0f;
    return m;
}

static void transform(const Mat4 *matrix, const float in[4], float out[4]) {
    for (int row = 0; row < 4; ++row) {
        out[row] = 0.0f;
        for (int col = 0; col < 4; ++col) {
            out[row] += matrix->m[row][col] * in[col];
        }
    }
}

static bool mat4_close(Mat4 a, Mat4 b) {
    for (int row = 0; row < 4; ++row) {
        for (int col = 0; col < 4; ++col) {
            if (fabsf(a.m[row][col] - b.m[row][col]) >= EPSILON) {
                return false;
            }
        }
    }
    return true;
}

static void assert_vec4_close(const float a[4], const float b[4]) {
    for (int i = 0; i < 4; ++i) {
        cr_assert_float_eq(a[i], b[i], EPSILON, "element %d: got %f, expected %f", i, a[i], b[i]);
    }
}

Test(mat4_mul, identity_is_multiplicative_identity) {
    Mat4 a = translation(1.0f, 2.0f, 3.0f);
    cr_assert(mat4_close(mat4_mul(mat4_identity(), a), a), "I * A should equal A");
    cr_assert(mat4_close(mat4_mul(a, mat4_identity()), a), "A * I should equal A");
}

Test(mat4_mul, translation_lives_in_last_column) {
    Mat4 t = translation(1.0f, 2.0f, 3.0f);
    const float point[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    float out[4];
    transform(&t, point, out);
    const float expected[4] = {1.0f, 2.0f, 3.0f, 1.0f};
    assert_vec4_close(out, expected);
}

Test(mat4_mul, order_matters) {
    Mat4 t = translation(1.0f, 2.0f, 3.0f);
    Mat4 s = scaling(2.0f);
    const float point[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float out[4];

    Mat4 ts = mat4_mul(t, s); /* T * S: scale, then translate */
    transform(&ts, point, out);
    const float expected_ts[4] = {3.0f, 4.0f, 5.0f, 1.0f};
    assert_vec4_close(out, expected_ts);

    Mat4 st = mat4_mul(s, t); /* S * T: translate, then scale */
    transform(&st, point, out);
    const float expected_st[4] = {4.0f, 6.0f, 8.0f, 1.0f};
    assert_vec4_close(out, expected_st);

    cr_assert(!mat4_close(ts, st), "T * S and S * T should differ");
}

Test(mat4_mul, composes_rotations) {
    Mat4 r = rotation_z_90();
    Mat4 rr = mat4_mul(r, r);
    const float point[4] = {1.0f, 0.0f, 0.0f, 1.0f};
    float out[4];

    transform(&r, point, out);
    const float expected_r[4] = {0.0f, 1.0f, 0.0f, 1.0f};
    assert_vec4_close(out, expected_r);

    transform(&rr, point, out);
    const float expected_rr[4] = {-1.0f, 0.0f, 0.0f, 1.0f}; /* 180 degrees */
    assert_vec4_close(out, expected_rr);
}

Test(mat4_mul, is_associative) {
    Mat4 t = translation(1.0f, 2.0f, 3.0f);
    Mat4 s = scaling(2.0f);
    Mat4 r = rotation_z_90();

    cr_assert(mat4_close(mat4_mul(mat4_mul(t, s), r), mat4_mul(t, mat4_mul(s, r))),
              "(T * S) * R should equal T * (S * R)");
}
