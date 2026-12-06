#include "math/vec3.h"

Vec3 vec3_sub(Vec3 a, Vec3 b) {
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

float vec3_dot(Vec3 a, Vec3 b) {
    return (a.x * b.x + a.y * b.y + a.z * b.z);
}

Vec3 vec3_cross(Vec3 a, Vec3 b) {
    
}
