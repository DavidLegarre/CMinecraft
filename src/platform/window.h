#pragma once
#include <stdbool.h>

typedef struct Window Window;

typedef enum {
    KEY_ESCAPE,
    KEY_W,
    KEY_A,
    KEY_S,
    KEY_D,
    KEY_SPACE,
    KEY_LEFT_SHIFT,
} Key;

Window *window_create(int width, int height, const char *title);
void window_destroy(Window *window);

bool window_should_close(const Window *window);
void window_request_close(Window *window);
void window_poll_events(void);
void window_swap_buffers(Window *window);

void window_framebuffer_size(const Window *window, int *width, int *height);
bool window_key_down(const Window *window, Key key);

double window_time(void);
bool window_cursor_delta(Window *window, double *dx, double *dy);
void window_set_cursor_captured(Window *window, bool captured);
void window_wait_events(void);
