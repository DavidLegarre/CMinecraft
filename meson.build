project('cminecraft', 'c',
  version: '0.1.0',
  default_options: ['c_std=c17', 'warning_level=3'])

cc  = meson.get_compiler('c')
m   = cc.find_library('m', required: false)
glfw = dependency('glfw3')
glew = dependency('glew')

shader_dir = join_paths(meson.current_source_dir(), 'src', 'shaders')
add_project_arguments('-DSHADER_DIR="@0@"'.format(shader_dir), language: 'c')

strict = ['-Wshadow', '-Wstrict-prototypes', '-Wmissing-prototypes', '-Wconversion']

executable('cmin',
  files('src/main.c',
        'src/demo.c',
        'src/platform/window.c',
        'src/renderer/shader.c',
        'src/renderer/mesh.c',
        'src/game/camera.c',
        'src/math/vec3.c',
        'src/math/mat4.c'),
  dependencies: [glfw, glew, m],
  include_directories: include_directories('src'),
  c_args: strict)

test_exe = executable('test_math', files('tests/test_math.c',
                                         'src/math/vec3.c',
                                         'src/math/mat4.c'),
  include_directories: include_directories('src'))
test('math', test_exe)
