cmake_minimum_required(VERSION 3.20)

project(gcore VERSION 0.1.0 LANGUAGES CXX)

option(GCORE_STRICT "Enable strict compiler warnings" ON)
option(GCORE_WARN_AS_ERROR "Treat warnings as errors" OFF)
option(GCORE_BUILD_EXAMPLES "Build example programs" ON)
option(GCORE_BUILD_TESTS "Build test programs" ON)

add_library(gcore
    src/diagnostic.cpp
    src/hash.cpp
    src/math.cpp
)

add_library(gcore::gcore ALIAS gcore)

target_include_directories(gcore
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_features(gcore PUBLIC cxx_std_20)

function(gcore_apply_warnings target_name)
    if(NOT GCORE_STRICT)
        return()
    endif()

    if(MSVC)
        target_compile_options(${target_name} PRIVATE /W4)
        if(GCORE_WARN_AS_ERROR)
            target_compile_options(${target_name} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target_name} PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Wconversion
            -Wshadow
        )
        if(GCORE_WARN_AS_ERROR)
            target_compile_options(${target_name} PRIVATE -Werror)
        endif()
    endif()
endfunction()

gcore_apply_warnings(gcore)

if(GCORE_BUILD_EXAMPLES)
    add_executable(gcore_demo examples/gcore_demo.cpp)
    target_link_libraries(gcore_demo PRIVATE gcore::gcore)
    target_compile_features(gcore_demo PRIVATE cxx_std_20)
    gcore_apply_warnings(gcore_demo)
endif()

if(GCORE_BUILD_TESTS)
    enable_testing()

    add_executable(gcore_tests tests/gcore_tests.cpp)
    target_link_libraries(gcore_tests PRIVATE gcore::gcore)
    target_compile_features(gcore_tests PRIVATE cxx_std_20)
    gcore_apply_warnings(gcore_tests)

    add_test(NAME gcore_tests COMMAND gcore_tests)
endif()
