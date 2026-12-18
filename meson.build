project('cminecraft', 'c',
  version: '0.1.0',
  default_options: ['c_std=c17', 'warning_level=3'])

cc  = meson.get_compiler('c')
m   = cc.find_library('m', required: false)
glfw = dependency('glfw3')
glew = dependency('glew')
criterion = dependency('criterion')

strict = ['-Wshadow', '-Wstrict-prototypes', '-Wmissing-prototypes', '-Wconversion']
add_project_arguments(strict, language: 'c')

# Headless logic, shared by the game and the tests. Keep GL/platform code out
# of here so it stays linkable and testable without a window.
cmin_core = static_library('cmin_core',
  files('src/math/vec3.c',
        'src/math/mat4.c'),
  include_directories: include_directories('src'))

executable('cmin',
  files('src/main.c',
        'src/demo.c',
        'src/platform/asset.c',
        'src/platform/window.c',
        'src/renderer/shader.c',
        'src/renderer/mesh.c',
        'src/game/camera.c'),
  link_with: cmin_core,
  dependencies: [glfw, glew, m],
  include_directories: include_directories('src'),
  install: true)

install_data(
  files('src/shaders/cube.vert', 'src/shaders/cube.frag'),
  install_dir: join_paths(get_option('datadir'), 'cminecraft', 'shaders'))

math_tests = ['test_math', 'test_math_mat_mul', 'test_math_mat_perspective', 'test_math_vec3']
foreach name : math_tests
  test_exe = executable(name,
    'tests/math/@0@.c'.format(name),
    link_with: cmin_core,
    include_directories: include_directories('src'),
    dependencies: [criterion, m])
  test(name, test_exe, suite: 'math', protocol: 'tap',
       args: ['--tap=/dev/stdout'])
endforeach
