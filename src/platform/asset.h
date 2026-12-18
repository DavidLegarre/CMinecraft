#pragma once

#include <stdbool.h>
#include <stddef.h>

/* Finds the shader directory from CMIN_SHADER_DIR or standard relative paths. */
bool asset_find_shader_dir(char *out, size_t out_size);
