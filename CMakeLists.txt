cmake_minimum_required(VERSION 3.9)

find_package(Git)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_CXX_STANDARD 20)

# O1 is actually good for debugging. The code is still fast,
# while still being kept intact, and the generated Assembly looks
# nicer than O0 or Og.
set(CMAKE_CXX_FLAGS_DEBUG "-O1 -g")

if(NOT DEFINED STANDARD_COMPLIANT)
    set(STANDARD_COMPLIANT CACHED On)
endif()

if(STANDARD_COMPLIANT)
    set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
else()
    set(CMAKE_CXX_FLAGS_RELEASE "-Ofast -DNDEBUG -march=native")
endif()

# TODO: is there a better way to set optimization flags?
if(OPTIMIZE_SPACE)
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -Oz")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -Oz")
endif()

project(Izuna CXX C)

file(
    GLOB
    SOURCE
    src/*
)

if(INCLUDE_C_BINDING)
    message(STATUS "Include C binding for Izuna")
    file(
        GLOB
        LIBC_SOURCE
        libc/*.cxx
        libc/*.c
    )
endif()

add_library(Izuna ${SOURCE} ${LIBC_SOURCE})

target_include_directories(
    Izuna
    PRIVATE
    ./include
)

target_compile_options(
    Izuna
    PRIVATE
    -Wall -Wextra -Werror -pedantic
)

if(ENABLE_ASAN)
    target_compile_options(
        Izuna
        PRIVATE
        -fsanitize=address
        -fno-omit-frame-pointer
    )

    target_link_options(
        Izuna
        PRIVATE
        -fsanitize=address
    )

    message(STATUS "AddressSanitizer enabled for Izuna")
endif()

if(CMAKE_INTERPROCEDURAL_OPTIMIZATION)
    message(STATUS "LTO enabled for Izuna")
endif()

if(BUILD_EXAMPLES)
    message(STATUS "Building Izuna examples")
    set(IZUNA_INCLUDE ${CMAKE_SOURCE_DIR}/include/)
    add_subdirectory(examples/)
endif()

if(Git_FOUND)
    execute_process(
        COMMAND ${GIT_EXECUTABLE} rev-parse --short HEAD
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_REVISION
        ERROR_QUIET OUTPUT_STRIP_TRAILING_WHITESPACE
    )
else()
    set(GIT_REVISION "N/A")
endif()

if(GIT_REVISION STREQUAL "")
    set(GIT_REVISION "N/A")
endif()

set_source_files_properties(
    src/version.cxx
    PROPERTY
    COMPILE_FLAGS
    -DIZUNA_GIT_REV=\\\"${GIT_REVISION}\\\"
)

install(
    TARGETS Izuna
    LIBRARY DESTINATION lib
)

install(
    DIRECTORY include/izuna
    DESTINATION include
)

