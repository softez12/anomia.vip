cmake_minimum_required(VERSION 3.16)
project(anomia LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

file(GLOB_RECURSE SOURCES
    "dllmain.cpp"
    "antiaim/*.cpp"
    "auth/*.cpp"
    "config/*.cpp"
    "core/*.cpp"
    "grenade/*.cpp"
    "hooks/*.cpp"
    "legit/*.cpp"
    "lua/*.cpp"
    "menu/*.cpp"
    "misc/*.cpp"
    "movement/*.cpp"
    "protection/*.cpp"
    "rage/*.cpp"
    "render/*.cpp"
    "sdk/*.cpp"
    "skins/*.cpp"
    "visuals/*.cpp"
)

# Dear ImGui 1.91.8 (vendored in third_party/imgui) — DX11/Win32 backends.
set(IMGUI_DIR ${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui)
file(GLOB IMGUI_SOURCES
    "${IMGUI_DIR}/*.cpp"
    "${IMGUI_DIR}/backends/*.cpp"
)

add_library(anomia SHARED ${SOURCES} ${IMGUI_SOURCES})

target_include_directories(anomia PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${IMGUI_DIR}
    ${IMGUI_DIR}/backends
)

target_link_libraries(anomia PRIVATE
    winhttp
    winmm
    ws2_32
    crypt32
    advapi32
    user32
    gdi32
    d3d11
    dxgi
    d3dcompiler
    opengl32
)

target_compile_options(anomia PRIVATE
    $<$<CONFIG:Release>:/O2 /GL>
)

target_link_options(anomia PRIVATE
    $<$<CONFIG:Release>:/LTCG /OPT:REF /OPT:ICF>
)
