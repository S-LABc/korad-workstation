cmake_minimum_required(VERSION 3.15)
project(KoradWorkstation VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

include(FetchContent)

# Static SDL2
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_JOYSTICK OFF CACHE BOOL "" FORCE)
set(SDL_HAPTIC OFF CACHE BOOL "" FORCE)
set(SDL_POWER OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-2.30.0
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL2)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.4
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imgui)

# Roboto-Medium.ttf convert to hex-string
file(READ "${imgui_SOURCE_DIR}/misc/fonts/Roboto-Medium.ttf" FONT_HEX HEX)
string(REGEX REPLACE "([0-9a-f][0-9a-f])" "0x\\1, " FONT_BYTES "${FONT_HEX}")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/RobotoMediumFont.hpp"
    "#pragma once\n"
    "static const unsigned char RobotoMedium_ttf[] = { ${FONT_BYTES} };\n"
)

FetchContent_Declare(
    implot
    GIT_REPOSITORY https://github.com/epezent/implot.git
    GIT_TAG v0.16
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(implot)

FetchContent_Declare(
    imguifiledialog
    GIT_REPOSITORY https://github.com/aiekick/ImGuiFileDialog.git
    GIT_TAG v0.6.7
    GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(imguifiledialog)

FetchContent_Declare(
    serial
    GIT_REPOSITORY https://github.com/wjwwood/serial.git
    GIT_TAG main
    GIT_SHALLOW TRUE
)
FetchContent_GetProperties(serial)
if(NOT serial_POPULATED)
    FetchContent_Populate(serial)
endif()

set(SERIAL_SOURCES
    ${serial_SOURCE_DIR}/src/serial.cc
    ${serial_SOURCE_DIR}/src/impl/win.cc
    ${serial_SOURCE_DIR}/src/impl/list_ports/list_ports_win.cc
)
add_library(serial STATIC ${SERIAL_SOURCES})
target_include_directories(serial PUBLIC ${serial_SOURCE_DIR}/include)
target_link_libraries(serial PUBLIC setupapi)

find_package(OpenGL REQUIRED)

file(GLOB IMGUI_SOURCES 
    ${imgui_SOURCE_DIR}/*.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_sdl2.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)

file(GLOB IMPLOT_SOURCES
    ${implot_SOURCE_DIR}/*.cpp
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/version.rc.in"
    "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
    @ONLY
)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/DisplayManager.cpp
    src/SerialManager.cpp
    src/KoradDevice.cpp
    src/AppUI.cpp
    ${IMGUI_SOURCES}
    ${IMPLOT_SOURCES}
    "${imguifiledialog_SOURCE_DIR}/ImGuiFileDialog.cpp"
    "${CMAKE_CURRENT_BINARY_DIR}/version.rc"
)

set_target_properties(${PROJECT_NAME} PROPERTIES 
    OUTPUT_NAME "Korad Workstation ${PROJECT_VERSION}"
    # Hide Windows CLI for Release and RelWithDebInfo
    WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>
)

target_include_directories(${PROJECT_NAME} PRIVATE 
    src
    "${CMAKE_CURRENT_BINARY_DIR}/generated"
    ${imgui_SOURCE_DIR}
    ${implot_SOURCE_DIR}
    "${imgui_SOURCE_DIR}/backends"
    ${imguifiledialog_SOURCE_DIR}
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    SDL2::SDL2-static
    SDL2::SDL2main 
    OpenGL::GL 
    serial
)

# Debug
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${imgui_SOURCE_DIR}/misc/fonts/Roboto-Medium.ttf"
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
)

# Release
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E $<IF:$<NOT:$<CONFIG:Debug>>,make_directory,true> "${CMAKE_SOURCE_DIR}/Release"
    COMMAND ${CMAKE_COMMAND} -E $<IF:$<NOT:$<CONFIG:Debug>>,copy_if_different,true>
        "$<TARGET_FILE:${PROJECT_NAME}>"
        "${CMAKE_SOURCE_DIR}/Release"
    COMMENT "Packaging Release files..."
)
