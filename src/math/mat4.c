#include "math/mat4.h"
#include <stddef.h>
#include <stdlib.h>

Mat4 mat4_identity(void) {
    return (Mat4){
        .m =
            {
                1.0f,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
                0.0f,
                0.0f,
                0.0f,
                0.0f,
                1.0f,
            },
    };
}
