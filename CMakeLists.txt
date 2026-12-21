# Build for cpp-simd-benchmark.
# The variant rules mirror the table in src/kernels/README.md: change both together.
cmake_minimum_required(VERSION 3.25)
project(simdbench LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)          # -std=c++23, not -std=gnu++23
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # build/compile_commands.json lists every object's flags

if(NOT CMAKE_CXX_COMPILER_ID STREQUAL "GNU" OR CMAKE_CXX_COMPILER_VERSION VERSION_LESS 15)
  message(FATAL_ERROR
    "simdbench needs GCC 15 or newer, found ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}.\n"
    "Configure with: cmake -B build -DCMAKE_CXX_COMPILER=g++-15")
endif()

# No CMAKE_BUILD_TYPE on purpose: -O3 comes from the flags below, and a
# Release build would add -DNDEBUG, which removes every assert().
set(SIMDBENCH_COMMON_FLAGS -O3 -Wall -Wextra -Wpedantic -Wshadow)

# Each part below is added only if its file exists, so the build works while the
# team adds files one at a time. This glob makes `cmake --build` re-run the
# configure step when a .cpp file is added or removed, which keeps those checks current.
file(GLOB_RECURSE SIMDBENCH_ALL_SOURCES CONFIGURE_DEPENDS
  ${PROJECT_SOURCE_DIR}/src/*.cpp
  ${PROJECT_SOURCE_DIR}/tests/*.cpp)

# ---- common: helpers shared by the runner and the tests ----------------------
# An INTERFACE library, so it works before src/common/ has any .cpp file. Each
# program that links it compiles these sources itself, with the common flags.
file(GLOB SIMDBENCH_COMMON_SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/common/*.cpp)
add_library(common INTERFACE)
target_sources(common INTERFACE ${SIMDBENCH_COMMON_SOURCES})
target_include_directories(common INTERFACE ${PROJECT_SOURCE_DIR}/src)
target_compile_options(common INTERFACE ${SIMDBENCH_COMMON_FLAGS})

# ---- kernels: one OBJECT library per row of the variant table ----------------
# simdbench_add_variant(<kernel> <ns> <source> [<extra flag>...])
#
# Builds one variant of a kernel, but only if <source> exists:
#   - compiles <source> as the target <kernel>_<ns>, with SIMDBENCH_COMMON_FLAGS,
#     the extra flags, -DVARIANT_NS=<ns> and src/ as an include directory;
#   - passes its object files, and the define SIMDBENCH_HAS_<KERNEL>_<NS> in upper
#     case, on to every target that links kernel_<kernel>.
# Keep the flags PRIVATE to <kernel>_<ns>. With -ffast-math on a link line, GCC
# links crtfastmath.o, which changes floating-point behaviour for the whole program.
function(simdbench_add_variant kernel ns source)
  # Step 1. Skip this variant when its source file does not exist yet.
  if (NOT EXISTS "${source}" )
    return()
  endif()
 
  # Step 2. Name the target <kernel>_<ns>, for example dot_scalar.
  set(target "${kernel}_${ns}")

  # Step 3. Make an OBJECT library: it compiles <source> to .o files and links nothing.
  add_library(${target} OBJECT "${source}" )

  # Step 4. Give it the common flags plus the extra flags. ARGN holds every
  #   argument after the third one, for example "-mavx2;-mfma".
  target_compile_options(${target} PRIVATE ${SIMDBENCH_COMMON_FLAGS} ${ARGN})

  # Step 5. Tell the code which namespace to use: -DVARIANT_NS=<ns>.
  target_compile_definitions(${target} PRIVATE VARIANT_NS=${ns})

  # Step 6. Let the source write #include "kernels/dot/dot.hpp": add src/.
  target_include_directories(${target} PRIVATE ${PROJECT_SOURCE_DIR}/src)

  # Step 7. Pass the .o files on to every target that links kernel_<kernel>.
  target_link_libraries(kernel_${kernel} INTERFACE $<TARGET_OBJECTS:${target}>)

  # Step 8. Make the define name in upper case, for example SIMDBENCH_HAS_DOT_SCALAR,
  #   and pass it on to kernel_<kernel> the same way.
  string(TOUPPER "SIMDBENCH_HAS_${kernel}_${ns}" has_define)
  target_compile_definitions(kernel_${kernel} INTERFACE ${has_define}=1)
endfunction()

set(SIMDBENCH_KERNELS dot grayscale blur)
foreach(k IN LISTS SIMDBENCH_KERNELS)
  set(dir ${PROJECT_SOURCE_DIR}/src/kernels/${k})
  add_library(kernel_${k} INTERFACE)
  target_include_directories(kernel_${k} INTERFACE ${PROJECT_SOURCE_DIR}/src)
  #                     kernel ns          source                 extra flags
  simdbench_add_variant(${k}   scalar      ${dir}/${k}_plain.cpp  -fno-tree-vectorize)
  simdbench_add_variant(${k}   autovec     ${dir}/${k}_plain.cpp  -mavx2 -mfma)
  simdbench_add_variant(${k}   avx2        ${dir}/${k}_avx2.cpp   -mavx2 -mfma)
  simdbench_add_variant(${k}   autofast    ${dir}/${k}_plain.cpp  -mavx2 -mfma -ffast-math)
  simdbench_add_variant(${k}   scalar_acc4 ${dir}/${k}_acc4.cpp   -fno-tree-vectorize)
endforeach()

# ---- probe: memory-bandwidth probe, built like an avx2 kernel variant --------
add_library(kernel_probe INTERFACE)
target_include_directories(kernel_probe INTERFACE ${PROJECT_SOURCE_DIR}/src)
simdbench_add_variant(probe avx2 ${PROJECT_SOURCE_DIR}/src/probe/bandwidth_read.cpp -mavx2 -mfma)

# ---- runner ------------------------------------------------------------------
if(EXISTS ${PROJECT_SOURCE_DIR}/src/main.cpp)
  add_executable(simdbench src/main.cpp)
  target_link_libraries(simdbench PRIVATE
    common kernel_dot kernel_grayscale kernel_blur kernel_probe)
endif()

# ---- tests: tests/test_<kernel>.cpp is a plain program, exit code 0 = pass ---
enable_testing()
foreach(k IN LISTS SIMDBENCH_KERNELS)
  if(EXISTS ${PROJECT_SOURCE_DIR}/tests/test_${k}.cpp)
    add_executable(test_${k} tests/test_${k}.cpp)
    target_link_libraries(test_${k} PRIVATE common kernel_${k})
    add_test(NAME ${k} COMMAND test_${k})
  endif()
endforeach()
