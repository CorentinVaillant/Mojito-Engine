project(
  'Mojito Engine',
  'cpp',
  default_options: [
    'cpp_std=c++20',
    'buildtype=debug',
    'b_ndebug=if-release',
  ],

  version: 'dev',
  meson_version: '>=1.1',

)

# Cpp source code

cmake = import('cmake')

vkb_options = cmake.subproject_options()
vkb_options.add_cmake_defines(
  {
    'VK_BOOTSTRAP_TEST': false,
    'VK_BOOTSTRAP_WERROR': false,
  },
)

vkb_sub = cmake.subproject('vk-bootstrap', options: vkb_options)
vkb_dep = vkb_sub.dependency('vk-bootstrap')

srcs = [
  'src/main.cpp',
  'src/backend/vulkan_backend.cpp',
  'src/backend/vk/queue.cpp',
  'src/backend/surface.cpp',
  'src/engine/game_engine.cpp',
  'src/stb_impl.cpp',
  'src/volk_impl.cpp',
  'src/vma_impl.cpp',
]
tests = ['test/test.cpp']

deps = [
  dependency('vulkan'),
  dependency('sdl3'),
  vkb_dep,
  dependency('imgui'),
  dependency('mjt_utils'),
  dependency('mjt_math'),
]

incdir = [
  include_directories('includes'),
  include_directories('thirdparty', is_system: true),
]

cpp_args = []
link_args = []
buildtype = get_option('buildtype')

if buildtype == 'debug'
  cpp_args += ['-DDEBUG_MODE', '-g3', '-O0']
elif buildtype == 'release'
  cpp_args += ['-DRELEASE_MODE', '-DNEBUG']
elif buildtype == 'debugoptimized'
  cpp_args += ['-DDEBUG_MODE']
endif

if get_option('profiler')
  cpp_args += ['-pg', '-fno-pie', '-fno-omit-frame-pointer']
  link_args += ['-pg', '-no-pie']
endif

subdir('shaders')

shader_dir = './shaders'
cpp_args += ['-DSHADER_DIR="@0@"'.format(shader_dir)]

message('cpp args : ', cpp_args)
message('link args : ', link_args)

executable(
  'Mojito',
  srcs,
  include_directories: incdir,
  dependencies: deps,
  cpp_args: cpp_args,
  link_args: link_args,
)