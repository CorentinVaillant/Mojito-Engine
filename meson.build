project(
  'Bugscraper Encore', 
  'cpp',
  default_options : ['cpp_std=c++23'],
  version : 'dev'
)

srcs = ['src/main.cpp']
tests = ['test/test.cpp']

deps = [
  dependency('vulkan')
]

incdir = [
  include_directories('includes')
]


executable(
  'BugEnc', 
  srcs, 
  include_directories : incdir,
  dependencies : deps
)