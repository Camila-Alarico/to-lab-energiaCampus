cmake_minimum_required(VERSION 3.21)

project(EnergiaCampus
    VERSION 0.1.0
    DESCRIPTION "Monitoreo de consumo energetico y alertas para un campus (MVC, C++20, Qt 6)"
    LANGUAGES CXX)

# --- Estandar y compilacion fuera del arbol -------------------------------
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_BINARY_DIR)
    message(FATAL_ERROR "Compile fuera del arbol: cmake -B build")
endif()

# --- Advertencias (RNF3) ---------------------------------------------------
if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# --- Qt 6 -------------------------------------------------------------------
find_package(Qt6 REQUIRED COMPONENTS Widgets Test Concurrent)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# --- Pruebas ------------------------------------------------------------------
enable_testing()

# --- Subproyectos (se activan al agregarse en los pasos siguientes) -----------
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/model/CMakeLists.txt")
    add_subdirectory(src/model)   # libreria estatica energia_model (C++ puro)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/app/CMakeLists.txt")
    add_subdirectory(src/app)     # ejecutable energia_app (Qt Widgets)
endif()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/CMakeLists.txt")
    add_subdirectory(tests)       # Qt Test + CTest
endif()