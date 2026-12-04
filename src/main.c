#include "demo.h"
#include "platform/window.h"
#include "renderer/gl.h"

int main(void) {
    Window *w = window_create(1280, 720, "CMinecraft");
    if (w == NULL) {
        return 1;
    }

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
        glViewport(0, 0, fbw, fbh);
        glClearColor(0.08f, 0.09f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        demo_draw(&demo);

        window_swap_buffers(w);
    }

    demo_destroy(&demo);
    window_destroy(w);
    return 0;
}
