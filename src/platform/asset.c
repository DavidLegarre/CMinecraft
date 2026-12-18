#define _POSIX_C_SOURCE 200809L

#include "platform/asset.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#if defined(__linux__)
#include <unistd.h>
#endif

static bool path_is_dir(const char *path) {
    struct stat info;
    return stat(path, &info) == 0 && S_ISDIR(info.st_mode);
}

bool asset_find_shader_dir(char *out, size_t out_size) {
    const char *env = getenv("CMIN_SHADER_DIR");
    if (env != NULL && env[0] != '\0') {
        const int written = snprintf(out, out_size, "%s", env);
        return written >= 0 && (size_t)written < out_size;
    }

    char exe_path[4096];
#if defined(__linux__)
    const ssize_t len = readlink("/proc/self/exe", exe_path, sizeof exe_path - 1);
    if (len > 0) {
        exe_path[(size_t)len] = '\0';
        char *slash = strrchr(exe_path, '/');
        if (slash != NULL) {
            *slash = '\0';
            static const char *const relative[] = {
                "shaders",
                "../share/cminecraft/shaders",
                "../src/shaders",
            };
            for (size_t i = 0; i < sizeof relative / sizeof relative[0]; ++i) {
                const int written = snprintf(out, out_size, "%s/%s", exe_path, relative[i]);
                if (written < 0 || (size_t)written >= out_size) {
                    continue;
                }
                if (path_is_dir(out)) {
                    return true;
                }
            }
        }
    }
#else
    (void)exe_path;
#endif

    static const char *const cwd_relative[] = {"src/shaders", "shaders"};
    for (size_t i = 0; i < sizeof cwd_relative / sizeof cwd_relative[0]; ++i) {
        if (path_is_dir(cwd_relative[i])) {
            const int written = snprintf(out, out_size, "%s", cwd_relative[i]);
            return written >= 0 && (size_t)written < out_size;
        }
    }
    return false;
}
