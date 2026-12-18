cmake_minimum_required(VERSION 3.20)

# Временная директория
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/tmp")

set(ENV{TMPDIR} "${CMAKE_BINARY_DIR}/tmp")
set(ENV{TMP}    "${CMAKE_BINARY_DIR}/tmp")
set(ENV{TEMP}   "${CMAKE_BINARY_DIR}/tmp")

project(Chess LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


# --------------------------------------------------
# Общие настройки
# --------------------------------------------------

include_directories(
    "${PROJECT_SOURCE_DIR}/include"
)

# --------------------------------------------------
# Исходники библиотеки
# --------------------------------------------------

file(GLOB_RECURSE LIB_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/chesslib/*.cpp"
)

# --------------------------------------------------
# Приложение
# --------------------------------------------------

add_executable(app
    app/main.cpp
    ${LIB_SOURCES}
)

target_compile_options(app PRIVATE
    -Wall
    -Wextra
    -O3
)

# --------------------------------------------------
# Google Test
# --------------------------------------------------

enable_testing()

find_package(GTest CONFIG REQUIRED)

add_executable(run_tests
    ${TEST_SOURCES}
    ${LIB_SOURCES}
)

target_include_directories(run_tests PRIVATE
    "${PROJECT_SOURCE_DIR}/include"
)

target_link_libraries(run_tests PRIVATE
    GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(run_tests)