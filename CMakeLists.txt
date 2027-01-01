# Author: AndreaTgc
# Description: Cmake build file for the idiom library. The goal is to compile
# everything down to a static lib that, when building for embedded systems, does
# not depend on the stdlib and can be technically dropped into any project
# without issues

cmake_minimum_required(VERSION 3.16)
project(idiom VERSION 0.1.0 LANGUAGES C)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(IDIOM_CORE_SOURCES
  src/basic.c
  src/io.c
  src/ini.c
  src/random.c
  src/memory.c
  src/format.c
  src/strings.c
  src/sorting.c
)

add_library(idiom_flags INTERFACE)
target_compile_features(idiom_flags INTERFACE c_std_99)
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(idiom_flags INTERFACE
    -Wall -Wextra -Wpedantic -Wconversion -Wsign-conversion -Wshadow)
elseif(MSVC)
  target_compile_options(idiom_flags INTERFACE /W4)
endif()

add_library(idiom STATIC ${IDIOM_CORE_SOURCES})
add_library(idiom::idiom ALIAS idiom)
target_include_directories(idiom PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

set_target_properties(idiom PROPERTIES C_STANDARD 99 C_EXTENSIONS OFF)
target_link_libraries(idiom PRIVATE idiom_flags)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(idiom PRIVATE
    -ffreestanding
    -fno-builtin
    -fno-math-errno)
  
  if (CMAKE_C_COMPILER_ID STREQUAL "GNU")
    target_compile_options(idiom PRIVATE -fno-tree-loop-distribute-patterns)
  endif()
endif()
