inc = include_directories(
  '.',
)

curl_dep = dependency('libcurl')

cc = meson.get_compiler('c')
platform_deps = []
if host_machine.system() == 'windows'
  platform_deps += cc.find_library('ws2_32')
endif

uglib_sources = files(
    'UgStdio.c',
    'UgString.c',
    'UgThread.c',
    'UgSocket.c',
    'UgUtil.c',
    'UgFileUtil.c',
    'UgArray.c',
    'UgList.c',
    'UgSLink.c',
    'UgOption.c',
    'UgUri.c',
    'UgNode.c',
    'UgData.c',
    'UgInfo.c',
    'UgRegistry.c',
    'UgValue.c',
    'UgEntry.c',
    'UgBuffer.c',
    'UgJson.c',
    'UgJson-custom.c',
    'UgJsonFile.c',
    'UgJsonrpc.c',
    'UgJsonrpcSocket.c',
    'UgJsonrpcCurl.c',
    'UgHtml.c',
    'UgHtmlEntry.c',
    'UgHtmlFilter.c',
)

uglib_lib = static_library(
    'uglib',
    uglib_sources,
    include_directories: inc,
    dependencies: [curl_dep, platform_deps],
)

uglib_dep = declare_dependency(
    link_with: uglib_lib,
    include_directories: inc,
    dependencies: [curl_dep, platform_deps],
)