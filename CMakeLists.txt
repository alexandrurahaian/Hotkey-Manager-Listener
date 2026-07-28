cmake_minimum_required(VERSION 3.20) # 3.20+ supports MSVC runtime settings cleanly
project(Hotkey_Manager)

set(CMAKE_CXX_STANDARD 20)

# Static linking for MSVC CRT (embeds runtime into .exe, no MSVCP140.dll needed)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Prevent MSVC from bringing in unreferenced functions/data
add_compile_options(
        $<$<CXX_COMPILER_ID:MSVC>:/GL>        # Program Database Link / Whole Program Optimization
        $<$<CXX_COMPILER_ID:MSVC>:/Gy>        # Enable Function-Level Linking (strips unused functions)
        $<$<CXX_COMPILER_ID:MSVC>:/Gw>        # Enable Global Data Optimization
        $<$<CXX_COMPILER_ID:MSVC>:/O2>        # Maximize Speed / Optimize size
)

add_executable(Hotkey_Manager WIN32 main.cpp
        Headers/filemanager.h
        Sources/filemanager.cpp
        Classes/Hotkey.cpp
        Classes/Hotkey.h
        Classes/InputHandler.cpp
        Classes/InputHandler.h
)

# MSVC Linker Optimizations
target_link_options(Hotkey_Manager PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/LTCG>          # Link-Time Code Generation (removes dead code globally)
        $<$<CXX_COMPILER_ID:MSVC>:/OPT:REF>       # Eliminates functions & data that are never referenced
        $<$<CXX_COMPILER_ID:MSVC>:/OPT:ICF>       # Perform COMDAT folding (merges identical code blocks)
)