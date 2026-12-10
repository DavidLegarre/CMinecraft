#include "game/camera.h"
#include "math/vec3.h"
#include <math.h>

static const float PITCH_LIMIT = 1.5533430f; /* 89 degrees */

static Vec3 look_direction(const Camera *camera) {
    const float cp = cosf(camera->pitch);
    return (Vec3){
        .x = sinf(camera->yaw) * cp,
        .y = sinf(camera->pitch),
        .z = -cosf(camera->yaw) * cp,
    };
}

static Vec3 horizontal_forward(const Camera *camera) {
    return (Vec3){.x = sinf(camera->yaw), .y = 0.0f, .z = -cosf(camera->yaw)};
}

Camera camera_create(Vec3 position) {
    return (Camera){.position = position, .yaw = 0.0f, .pitch = 0.0f};
}

void camera_turn(Camera *camera, float delta_yaw, float delta_pitch) {
    camera->yaw += delta_yaw;
    camera->pitch += delta_pitch;
    if (camera->pitch > PITCH_LIMIT) {
        camera->pitch = PITCH_LIMIT;
    }
    if (camera->pitch < -PITCH_LIMIT) {
        camera->pitch = -PITCH_LIMIT;
    }
}

void camera_move(Camera *camera, float forward, float right) {
    const Vec3 f = horizontal_forward(camera);
    const Vec3 r = vec3_cross(f, (Vec3){0.0f, 1.0f, 0.0f});
    const Vec3 delta = vec3_add(vec3_scale(f, forward), vec3_scale(r, right));
    camera->position = vec3_add(camera->position, delta);
}

Mat4 camera_view(const Camera *camera) {
    const Vec3 target = vec3_add(camera->position, look_direction(camera));
    return mat4_look_at(camera->position, target, (Vec3){0.0f, 1.0f, 0.0f});
}
