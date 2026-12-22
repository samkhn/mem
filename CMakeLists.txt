cmake_minimum_required(VERSION 3.5)

project(xmem LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(slab INTERFACE include/slab.h)
target_include_directories(slab INTERFACE include/)

add_executable (slab_example example/slab_example.cc)
target_link_libraries (slab_example PRIVATE slab)

function (add_memcheck_target base_target)
  set(mem_target "${base_target}_memcheck")
  get_target_property(target_sources ${base_target} SOURCES)
  add_executable(${mem_target} ${target_sources})
  get_target_property(target_includes ${base_target} INCLUDE_DIRECTORIES)
  if (target_includes)
    target_include_directories(${mem_target} PRIVATE ${target_includes})
  endif()
  get_target_property(target_libs ${base_target} LINK_LIBRARIES)
  if (target_libs)
    target_link_libraries(${mem_target} PRIVATE ${target_libs})
  endif()
  target_compile_options(${mem_target} PRIVATE
    -O1
    -g
    -fno-omit-frame-pointer
    -fsanitize=address,leak,undefined
    -fno-sanitize-recover=undefined
  )
  target_link_options(${mem_target} PRIVATE -fsanitize=address,leak,undefined -fno-sanitize-recover=undefined)
  add_custom_target(run_${mem_target}
    COMMAND ${CMAKE_COMMAND} -E env ASAN_OPTIONS=detect_leaks=1 $<TARGET_FILE:${mem_target}> ${ARGN}
    DEPENDS ${mem_target}
    WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
    USES_TERMINAL
    COMMENT "Running ${mem_target} with LeakSanitizer..."
  )
endfunction()

add_memcheck_target (slab_example)
