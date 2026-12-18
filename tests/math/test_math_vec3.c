#include <criterion/criterion.h>

#include "math/vec3.h"

Test(vec3_normalize, zero_vector_yields_zero) {
    const Vec3 n = vec3_normalize((Vec3){0.0f, 0.0f, 0.0f});
    cr_assert_float_eq(n.x, 0.0f, 1e-6f);
    cr_assert_float_eq(n.y, 0.0f, 1e-6f);
    cr_assert_float_eq(n.z, 0.0f, 1e-6f);
}

Test(vec3_normalize, result_has_unit_length) {
    const Vec3 n = vec3_normalize((Vec3){3.0f, 0.0f, 4.0f});
    cr_assert_float_eq(vec3_dot(n, n), 1.0f, 1e-6f);
    cr_assert_float_eq(n.x, 0.6f, 1e-6f);
    cr_assert_float_eq(n.z, 0.8f, 1e-6f);
}
