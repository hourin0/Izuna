cmake_minimum_required(VERSION 3.9)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
set(CMAKE_CXX_STANDARD 20)

project(Izuna CXX C)

file(
    GLOB
    SOURCE
    src/*
)

add_library(Izuna ${SOURCE})

target_include_directories(
    Izuna
    PRIVATE
    ./include
)

target_compile_options(
    Izuna
    PRIVATE
    -O1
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

if(ENABLE_LTO)
    set_property(
        TARGET Izuna
        PROPERTY INTERPROCEDURE_OPTIMZATION TRUE
    )

    message(STATUS "LTO enabled for Izuna")
endif()

if(BUILD_EXAMPLES)
    message(STATUS "Building Izuna examples")
    set(IZUNA_INCLUDE ${CMAKE_SOURCE_DIR}/include/)
    add_subdirectory(examples/)
endif()

install(
    TARGETS Izuna
    LIBRARY DESTINATION lib
)

install(
    DIRECTORY include/izuna
    DESTINATION include
)

