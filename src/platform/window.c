#include "platform/window.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "renderer/gl.h"

struct Window {
    GLFWwindow *handle;
};

static void on_glfw_error(int code, const char *description) {
    fprintf(stderr, "GLFW error %d: %s\n", code, description);
}

static void kill_window(GLFWwindow *window) {
    glfwDestroyWindow(window);
    glfwTerminate();
}

Window *window_create(int width, int height, const char *title) {
    glfwSetErrorCallback(on_glfw_error);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, 24);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
#if defined(__linux__)
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif

    if (!glfwInit()) {
        return NULL;
    }
    GLFWwindow *handle = glfwCreateWindow(width, height, title, NULL, NULL);
    if (handle == NULL) {
        glfwTerminate();
        return NULL;
    }
    glfwMakeContextCurrent(handle);
    glfwSwapInterval(1);
    glewExperimental = GL_TRUE;
    GLenum glew_status = glewInit();
    if (glew_status != GLEW_OK) {
        fprintf(stderr, "GLEW init failed: %s \n", (const char *)glewGetErrorString(glew_status));
        kill_window(handle);
        return NULL;
    }
    (void)glGetError();

    Window *main_window = calloc(1, sizeof *main_window);
    if (main_window == NULL) {
        kill_window(handle);
        return NULL;
    }
    main_window->handle = handle;
    fprintf(stderr, "OpenGL %s | %s\n", (const char *)glGetString(GL_VERSION),
            (const char *)glGetString(GL_RENDERER));
    return main_window;
}

void window_destroy(Window *window) {
    if (window == NULL) {
        return;
    }
    kill_window(window->handle);
    free(window);
}

bool window_should_close(const Window *window) {
    return glfwWindowShouldClose(window->handle) != 0;
}
void window_request_close(Window *window) {
    glfwSetWindowShouldClose(window->handle, GLFW_TRUE);
}
void window_poll_events(void) {
    glfwPollEvents();
}
void window_swap_buffers(Window *window) {
    glfwSwapBuffers(window->handle);
}

void window_framebuffer_size(const Window *window, int *width, int *height) {
    glfwGetFramebufferSize(window->handle, width, height);
}
bool window_key_down(const Window *window, int code) {
    if (code == GLFW_KEY_UNKNOWN) {
        return false;
    }
    return glfwGetKey(window->handle, code) == GLFW_PRESS;
}
