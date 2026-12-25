cmake_minimum_required(VERSION 3.28)
project(catcafe_web LANGUAGES C CXX)
include(FetchContent)
set(BUILD_SHARED_LIBS OFF)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)
FetchContent_Declare(SFML
    URL https://codeload.github.com/Zombieschannel/SFML/tar.gz/e6411bb48741e93045a2b1c3adc8e6783fcd6f70
    PATCH_COMMAND patch -p1 -i "${CMAKE_CURRENT_LIST_DIR}/sfml-web.patch"
    EXCLUDE_FROM_ALL)
FetchContent_MakeAvailable(SFML)

set(ROOT "${CMAKE_CURRENT_SOURCE_DIR}/..")
file(GLOB_RECURSE SOURCES "${ROOT}/src/*.cpp")
add_executable(index ${SOURCES})
set_target_properties(index PROPERTIES SUFFIX ".html")
target_compile_features(index PRIVATE cxx_std_20)
target_include_directories(index BEFORE PRIVATE shim)
foreach(dir app dining food graphics kitchen machines shop system)
    target_include_directories(index PRIVATE "${ROOT}/src/${dir}")
endforeach()
target_link_libraries(index PRIVATE SFML::Graphics)
target_link_options(index PRIVATE
    -sASYNCIFY -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=4mb -sFORCE_FILESYSTEM
    -sUSE_SDL=0 -sFULL_ES2 -sGL_EXPLICIT_UNIFORM_LOCATION -sGL_EXPLICIT_UNIFORM_BINDING
    "--shell-file=${CMAKE_CURRENT_SOURCE_DIR}/shell.html"
    "--preload-file=${ROOT}/assets@/assets")
