cmake_minimum_required(VERSION 3.9)

set(CMAKE_CXX_STANDARD 20)

file(
    GLOB
    EXAMPLE_SOURCES
    *.c
    *.cxx
)

foreach(EXAMPLE_SOURCE ${EXAMPLE_SOURCES})
    get_filename_component(EXAMPLE_NAME ${EXAMPLE_SOURCE} NAME)
    string(REPLACE ".cxx" "" EXAMPLE_NAME ${EXAMPLE_NAME})
    string(REPLACE ".c" "" EXAMPLE_NAME ${EXAMPLE_NAME})

    add_executable(${EXAMPLE_NAME} ${EXAMPLE_SOURCE})

    target_link_libraries(${EXAMPLE_NAME} PRIVATE Izuna)
    target_include_directories(${EXAMPLE_NAME} PRIVATE ${IZUNA_INCLUDE})
endforeach()

