#include "demo.h"
#include "game/camera.h"
#include "platform/asset.h"
#include "platform/window.h"
#include "renderer/gl.h"
#include <stdio.h>

#include <math.h>

static const float FOV_Y = 70.0f * 3.14159265f / 180.0f;
static const float MOVE_SPEED = 4.0f;          /* world units per second */
static const float MOUSE_SENSITIVITY = 0.002f; /* radians per pixel */
static const float MAX_DELTA_TIME = 0.1f;      /* seconds */

int main(void) {
    char shader_path[4096];
    if (!asset_find_shader_dir(shader_path, sizeof shader_path)) {
        fprintf(stderr, "main: shader directory not found; set CMIN_SHADER_DIR\n");
        return 1;
    }

    Window *w = window_create(1280, 720, "CMinecraft");
    if (w == NULL) {
        return 1;
    }

    glEnable(GL_DEPTH_TEST);

    Demo demo;
    if (!demo_init(&demo, shader_path)) {
        window_destroy(w);
        return 1;
    }

    /* Standing on +Z looking down -Z at the cube (yaw 0, pitch 0). */
    Camera camera = camera_create((Vec3){0.0f, 0.5f, 4.0f});
    window_set_cursor_captured(w, true);
    double previous_time = window_time();

    while (!window_should_close(w)) {
        window_poll_events();

        const double now = window_time();
        float dt = (float)(now - previous_time);
        previous_time = now;
        if (dt > MAX_DELTA_TIME) {
            dt = MAX_DELTA_TIME;
        }

        if (window_key_down(w, KEY_ESCAPE)) {
            window_set_cursor_captured(w, false);
            window_request_close(w);
        }

        double cursor_dx = 0.0;
        double cursor_dy = 0.0;
        if (window_cursor_delta(w, &cursor_dx, &cursor_dy)) {
            camera_turn(&camera, (float)cursor_dx * MOUSE_SENSITIVITY,
                        (float)-cursor_dy * MOUSE_SENSITIVITY);
        }

        float walk = 0.0f;
        float strafe = 0.0f;
        if (window_key_down(w, KEY_W)) {
            walk += 1.0f;
        }
        if (window_key_down(w, KEY_S)) {
            walk -= 1.0f;
        }
        if (window_key_down(w, KEY_D)) {
            strafe += 1.0f;
        }
        if (window_key_down(w, KEY_A)) {
            strafe -= 1.0f;
        }

        const float input_length = sqrtf(walk * walk + strafe * strafe);
        if (input_length > 0.0f) {
            walk /= input_length;
            strafe /= input_length;
            camera_move(&camera, walk * MOVE_SPEED * dt, strafe * MOVE_SPEED * dt);
        }

        int fbw = 0;
        int fbh = 0;
        window_framebuffer_size(w, &fbw, &fbh);
        if (fbw <= 0 || fbh <= 0) {
            window_wait_events();
            continue;
        }
        const float aspect = (float)fbw / (float)fbh;

        const Mat4 projection = mat4_perspective(FOV_Y, aspect, 0.1f, 100.0f);
        const Mat4 view = camera_view(&camera);
        const Mat4 view_proj = mat4_mul(projection, view);

        glViewport(0, 0, fbw, fbh);
        glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        demo_draw(&demo, view_proj);
        window_swap_buffers(w);
    }

    demo_destroy(&demo);
    window_destroy(w);
    return 0;
}
