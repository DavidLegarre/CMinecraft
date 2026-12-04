#include "platform/window.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "renderer/gl.h"

/* Implementation details, defined at the bottom. The declarations exist only
 * so the public API can be read top-down. */
static void on_glfw_error(int code, const char *description);
static bool init_glfw(void);
static void set_context_hints(void);
static bool init_gl_loader(void);
static void log_gl_info(void);
static void shutdown_glfw(GLFWwindow *handle);

struct Window {
    GLFWwindow *handle;
};

enum {
    CONTEXT_VERSION_MAJOR = 4,
    CONTEXT_VERSION_MINOR = 6,
    DEPTH_BUFFER_BITS = 24,
};

Window *window_create(int width, int height, const char *title) {
    if (!init_glfw()) {
        return NULL;
    }

    set_context_hints();

    GLFWwindow *handle = glfwCreateWindow(width, height, title, NULL, NULL);
    if (handle == NULL) {
        shutdown_glfw(NULL);
        return NULL;
    }

    glfwMakeContextCurrent(handle);
    glfwSwapInterval(1);

    if (!init_gl_loader()) {
        shutdown_glfw(handle);
        return NULL;
    }

    Window *window = calloc(1, sizeof *window);
    if (window == NULL) {
        fprintf(stderr, "window: failed to allocate Window\n");
        shutdown_glfw(handle);
        return NULL;
    }

    window->handle = handle;
    log_gl_info();
    return window;
}

void window_destroy(Window *window) {
    if (window == NULL) {
        return;
    }
    shutdown_glfw(window->handle);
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

/* --- Implementation details --- */

static void on_glfw_error(int code, const char *description) {
    fprintf(stderr, "GLFW error %d: %s\n", code, description);
}

static bool init_glfw(void) {
    glfwSetErrorCallback(on_glfw_error);

#if defined(__linux__)
    glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif

    if (!glfwInit()) {
        fprintf(stderr, "window: GLFW init failed\n");
        return false;
    }
    return true;
}

static void set_context_hints(void) {
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, CONTEXT_VERSION_MAJOR);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, CONTEXT_VERSION_MINOR);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_DEPTH_BITS, DEPTH_BUFFER_BITS);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
}

static bool init_gl_loader(void) {
    glewExperimental = GL_TRUE;

    GLenum status = glewInit();
    if (status != GLEW_OK) {
        fprintf(stderr, "window: GLEW init failed: %s\n", (const char *)glewGetErrorString(status));
        return false;
    }

    /* GLEW can leave a spurious GL_INVALID_ENUM after core-profile init. */
    (void)glGetError();
    return true;
}

static void log_gl_info(void) {
    fprintf(stderr, "OpenGL %s | %s\n", (const char *)glGetString(GL_VERSION),
            (const char *)glGetString(GL_RENDERER));
}

static void shutdown_glfw(GLFWwindow *handle) {
    if (handle != NULL) {
        glfwDestroyWindow(handle);
    }
    glfwTerminate();
}
