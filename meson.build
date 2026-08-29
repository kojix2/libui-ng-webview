project('libui-ng-webview', ['c', 'cpp'],
  version: '0.1.0',
  license: 'MIT',
  meson_version: '>=0.58.0',
  default_options: [
    'c_std=c11',
    'cpp_std=c++14',
    'warning_level=3',
  ])

host = host_machine.system()
cc = meson.get_compiler('c')

libui_inc_path = get_option('libui_include')
libui_libdir = get_option('libui_libdir')
if libui_inc_path == '' or libui_libdir == ''
  error('Set -Dlibui_include=/path/to/headers and -Dlibui_libdir=/path/to/lib')
endif

libui_inc = include_directories(libui_inc_path)
libui_lib = cc.find_library('ui', dirs: [libui_libdir], required: true)
libui_dep = declare_dependency(
  include_directories: libui_inc,
  dependencies: libui_lib)

inc = include_directories('.')
platform_deps = [libui_dep]
platform_includes = [inc]

if host == 'linux' or host == 'freebsd' or host == 'openbsd' or host == 'netbsd'
  src = 'unix/webview.c'
  platform_deps += [dependency('gtk+-3.0'), dependency('webkit2gtk-4.1')]
elif host == 'darwin'
  add_languages('objc', native: false)
  src = 'darwin/webview.m'
  platform_deps += [dependency('appleframeworks', modules: ['AppKit', 'WebKit'])]
elif host == 'windows'
  src = 'windows/webview.cpp'
  webview2_include = get_option('webview2_include')
  if webview2_include != ''
    platform_includes += include_directories(webview2_include)
  endif
  platform_deps += [
    cc.find_library('advapi32'),
    cc.find_library('ole32'),
    cc.find_library('shell32'),
    cc.find_library('shlwapi'),
    cc.find_library('user32'),
    cc.find_library('version'),
  ]
else
  error('Unsupported platform: ' + host)
endif

webview_lib = library('ui-webview', src,
  include_directories: platform_includes,
  dependencies: platform_deps,
  c_args: ['-DUI_WEBVIEW_BUILD'],
  cpp_args: ['-DUI_WEBVIEW_BUILD'],
  objc_args: ['-DUI_WEBVIEW_BUILD'],
  install: true)

install_headers('ui_webview.h')

if get_option('examples')
  executable('ui-webview-basic', 'examples/basic.c',
    include_directories: inc,
    dependencies: platform_deps,
    link_with: webview_lib)

  executable('ui-webview-browser', 'examples/browser.c',
    include_directories: inc,
    dependencies: platform_deps,
    link_with: webview_lib)
endif

if get_option('tests')
  smoke = executable('ui-webview-smoke', 'tests/smoke.c',
    include_directories: inc,
    dependencies: platform_deps,
    link_with: webview_lib)
  test('smoke', smoke, timeout: 30)
endif
