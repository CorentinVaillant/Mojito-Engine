project('vulkan-utility-libraries', 'cpp', version: 'v1.4.363')

vk_utility_headers_dep = declare_dependency(
  include_directories: include_directories('include'),
  dependencies: dependency('vulkan-headers'),
  version: meson.project_version(),
)
meson.override_dependency('vulkan-utility-headers', vk_utility_headers_dep)