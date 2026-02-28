cmake_minimum_required(VERSION 3.14)
project(Tetris VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Añadir el directorio de includes
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

set(CORE_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Board.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Tetromino.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/GameEngine.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/core/Timer.cpp
)

set(PLATFORM_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/ConsoleInput.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/src/platform/ConsoleRenderer.cpp
)

# Añadir el ejecutable principal
add_executable(tetris_app
    src/main.cpp
    ${CORE_SOURCES}
    ${PLATFORM_SOURCES}
)

# Configuración de Google Test
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/03597a01ee50ed33e9dfd640b249b4be3799d395.zip
)
# Para Windows: evitar que GTest sobrescriba configuraciones de runtime de MSVC
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_subdirectory(tests)
