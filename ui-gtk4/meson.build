gnome = import('gnome')

# Include directories
ui_inc = include_directories(
  '.',
  '../uget',
  '../uglib',
)

gtk_dep = dependency('gtk4')

resources = gnome.compile_resources(
  'gtk4-resources',
  'gresource.xml',
)

# Application sources
ui_sources = files(
  '../uget/UgetNode.c',
  '../uget/UgetData.c',
  '../uget/UgetEvent.c',
  '../uget/UgetFiles.c',
  '../uget/UgetA2cf.c',
  '../uget/UgetCurl.c',
  '../uget/UgetPlugin.c',
  '../uget/UgetPluginCurl.c',
  '../uget/UgetTask.c',
  'UgtkNodeItem.c',
  'main.c'
)

# Executable
executable(
  'uget-gtk4',
  [ui_sources, resources],
  include_directories: ui_inc,
  c_args: ['-DHAVE_GLIB'],
  install: true,
  dependencies: [gtk_dep, uglib_dep],
)
