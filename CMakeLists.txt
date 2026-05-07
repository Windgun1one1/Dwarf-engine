cmake_minimum_required(VERSION 3.31)
project(asciive)

set(CMAKE_CXX_STANDARD 23)

add_compile_options(-Og)

add_executable(asciive main.cpp
        "Dwarf Engine/engine.cpp"
        "Dwarf Engine/engine.h"
        "Dwarf Engine/defs.h"
        "Dwarf Engine/window.cpp"
        "Dwarf Engine/window.h"
        "Dwarf Engine/EngineClass.cpp"
        "Dwarf Engine/Renderer.cpp"
        "Dwarf Engine/DwarfEngine.h"
        "Dwarf Engine/ui.cpp"
        "Dwarf Engine/ui.h"
        "Dwarf Engine/lib.cpp"
        "Dwarf Engine/lib.h"
        "Dwarf Engine/anonymous_map.tpp"
        "Dwarf Engine/anonymous_map.h"
        "Dwarf Engine/entity.cpp"
        "Dwarf Engine/entity.h"
        "Dwarf Engine/circular_buffer.tpp"
        "Dwarf Engine/circular_buffer.h"
        game.cpp
        game.h
        "Dwarf Engine/utils.cpp"
        "Dwarf Engine/utils.h"
        components.h
        "components.cpp"
        "Dwarf Engine/builtin_components.cpp"
        "Dwarf Engine/builtin_components.h")

target_link_libraries(asciive PRIVATE SDL3.so)
