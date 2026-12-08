#include "demo.h"
#include "platform/window.h"
#include "renderer/gl.h"

const float fov_y = 70.0f * 3.14159265f / 180.0f;

int main(void) {
    Window *w = window_create(1280, 720, "CMinecraft");
    if (w == NULL) {
        return 1;
    }

    glEnable(GL_DEPTH_TEST);

    Demo demo;
    if (!demo_init(&demo)) {
        window_destroy(w);
        return 1;
    }

    while (!window_should_close(w)) {
        window_poll_events();

        if (window_key_down(w, GLFW_KEY_ESCAPE)) {
            window_request_close(w);
        }

        int fbw = 0;
        int fbh = 0;
        window_framebuffer_size(w, &fbw, &fbh);
        const float aspect = (float)fbw / (float)fbh;

        const Mat4 projection = mat4_perspective(fov_y, aspect, 0.1f, 100.0f);
        const Mat4 view = mat4_look_at((Vec3){0, 0, 3}, (Vec3){1, 0, 0}, (Vec3){0, 1, 0});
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
