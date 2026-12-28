project('vulkan-headers', 'cpp', version: 'v1.4.363')

vulkan_headers_dep = declare_dependency(
  include_directories: include_directories('include'),
  version: meson.project_version(),
)

meson.override_dependency('vulkan-headers', vulkan_headers_dep)