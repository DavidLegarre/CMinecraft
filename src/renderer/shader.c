#include "renderer/shader.h"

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
        return 0; /* add this */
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

bool shader_init(Shader *shader, const char *vert_path, const char *frag_path) {
    shader->program = 0;

    char *vert_source = read_file(vert_path);
    char *frag_source = read_file(frag_path);
    if (vert_source == NULL || frag_source == NULL) {
        free(vert_source);
        free(frag_source);
        return false;
    }

    GLuint vert = compile_shader(GL_VERTEX_SHADER, vert_source, vert_path);
    GLuint frag = compile_shader(GL_FRAGMENT_SHADER, frag_source, frag_path);
    free(vert_source);
    free(frag_source);

    if (vert == 0 || frag == 0) {
        glDeleteShader(vert);
        glDeleteShader(frag);
        return false;
    }

    GLuint program = glCreateProgram();
    if (program == 0) {
        glDeleteShader(vert);
        glDeleteShader(frag);
        return false;
    }

    glAttachShader(program, vert);
    glAttachShader(program, frag);
    glLinkProgram(program);
    glDetachShader(program, vert);
    glDetachShader(program, frag);
    glDeleteShader(vert);
    glDeleteShader(frag);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        GLint length = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
        if (length > 0) {
            char *log = malloc((size_t)length);
            if (log != NULL) {
                glGetProgramInfoLog(program, length, NULL, log);
                fprintf(stderr, "shader: link failed:\n%s\n", log);
                free(log);
            }
        }
        glDeleteProgram(program);
        return false;
    }

    shader->program = program;
    return true;
}

void shader_destroy(Shader *shader) {
    if (shader->program != 0) {
        glDeleteProgram(shader->program);
        shader->program = 0;
    }
}

void shader_use(const Shader *shader) {
    glUseProgram(shader->program);
}
