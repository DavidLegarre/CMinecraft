#pragma once

#include "math/mat4.h"

typedef struct {
    Vec3 position;
    float yaw;   /* radians, 0 looks down -Z, +yaw turns right */
    float pitch; /* radians, +looks up, clamped to +-89 deg */
} Camera;

Camera camera_create(Vec3 position);
void camera_turn(Camera *camera, float delta_yaw, float delta_pitch);
void camera_move(Camera *camera, float forward, float right);
Mat4 camera_view(const Camera *camera);
