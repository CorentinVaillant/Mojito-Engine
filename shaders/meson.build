fs = import('fs')

slangc = find_program('slangc')

shader_sources = files(
  '2d_pipeline.slang',
  'compute.slang',
  'mesh.slang',
  'test_compute.slang',
)

shader_modules = files(
  'modules/math.slang',
  'modules/randoms.slang',
)

slang_args = [
  '-matrix-layout-row-major',
  '-target', 'spirv',
  '-profile', 'spirv_1_5',
  '-fvk-use-entrypoint-name',
  '-I', meson.current_source_dir() / 'modules',
]

if get_option('buildtype') == 'debug'
  slang_args += ['-g', '-O0']
else
  slang_args += ['-O3']
endif

shader_targets = []
foreach ex_src : shader_sources
  shader_targets += custom_target(
    fs.stem(ex_src) + '_spv',
    input: ex_src,
    output: fs.stem(ex_src) + '.spv',
    command: [slangc, '@INPUT@', slang_args, '-o', '@OUTPUT@'],
    depend_files: shader_modules,
    build_by_default: true,
  )
endforeach

alias_target('shaders', shader_targets)
