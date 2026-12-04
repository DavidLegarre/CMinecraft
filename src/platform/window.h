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
void window_destroy(Window *w);

bool window_should_close(const Window *w);
void window_request_close(Window *w);
void window_poll_events(void);
void window_swap_buffers(Window *w);

void window_framebuffer_size(const Window *w, int *width, int *height);
bool window_key_down(const Window *w, Key key);
