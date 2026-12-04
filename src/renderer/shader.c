#include "renderer/shader.h"

#include <GL/glext.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static char *read_file(const char *path) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        fprintf(stderr, "shader: cannot open %s\n", path);
        return NULL;
    }
    if (fseek(file, 0, SEEK_END)) {
        fclose(file);
        return NULL;
    }
    long size = ftell(file);
    if (size < 0) {
        fclose(file);
        return NULL;
    }
    rewind(file);

    char *data = malloc((size_t)size + 1);
    if (data == NULL) {
        fclose(file);
        return NULL;
    }
    size_t read = fread(data, 1, (size_t)size, file);
    fclose(file);
    if (read != (size_t)size) {
        free(data);
        return NULL;
    }
    data[(size_t)size] = '\0';
    return data;
}

static GLuint compile_shader(GLenum type, const char *source, const char *path) {
    GLuint shader = glCreateShader(type);
    if (shader == 0) {
        fprintf(stderr, "shader: glCreateShader failed for %s\n", path);
    }

    const GLchar *const sources[] = {source};
    glShaderSource(shader, 1, sources, NULL);
    glCompileShader(shader);

    GLint compiled = 0;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (!compiled) {
        GLint length = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
        if (length > 0) {
            char *log = malloc((size_t)length);
            if (log != NULL) {
                glGetShaderInfoLog(shader, length, NULL, log);
                fprintf(stderr, "shader: %s failed to compile: \n%s\n", path, log);
                free(log);
            }
        }
        glDeleteShader(shader);
        return 0;
    }
    return shader;
}
