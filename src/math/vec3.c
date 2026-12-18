#include "math/vec3.h"
#include <assert.h>
#include <math.h>

Vec3 vec3_add(Vec3 a, Vec3 b) {
    Vec3 result = {
        .x = 0,
        .y = 0,
        .z = 0,
    };
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;

    return result;
}

Vec3 vec3_sub(Vec3 a, Vec3 b) {
    Vec3 result = {
        .x = 0,
        .y = 0,
        .z = 0,
    };
    result.x = a.x - b.x;
    result.y = a.y - b.y;
    result.z = a.z - b.z;

    return result;
}
float vec3_dot(Vec3 a, Vec3 b) {
    return (a.x * b.x + a.y * b.y + a.z * b.z);
}

Vec3 vec3_cross(Vec3 a, Vec3 b) {
    return (Vec3){
        .x = a.y * b.z - a.z * b.y,
        .y = a.z * b.x - a.x * b.z,
        .z = a.x * b.y - a.y * b.x,
    };
}

Vec3 vec3_normalize(Vec3 a) {
    const float len_sq = vec3_dot(a, a);
    if (len_sq < 1e-12f) {
        return (Vec3){0}; /* length ~0 has no direction */
    }
    return vec3_scale(a, 1.0f / sqrtf(len_sq));
}

Vec3 vec3_scale(Vec3 v, float scalar) {
    return (Vec3){.x = v.x * scalar, .y = v.y * scalar, .z = v.z * scalar};
}
