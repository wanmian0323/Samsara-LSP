cmake_minimum_required(VERSION 3.22)
project(samsara LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(IMGUI third_party/imgui)
add_library(imgui STATIC
    ${IMGUI}/imgui.cpp ${IMGUI}/imgui_draw.cpp
    ${IMGUI}/imgui_tables.cpp ${IMGUI}/imgui_widgets.cpp
    ${IMGUI}/backends/imgui_impl_opengl3.cpp)
target_include_directories(imgui PUBLIC ${IMGUI} ${IMGUI}/backends)
target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_ES3)
add_library(samsara_ui SHARED platform/Bridge.cpp)
target_compile_options(samsara_ui PRIVATE -Wall -Wextra -Wno-missing-field-initializers)
target_link_libraries(samsara_ui PRIVATE imgui GLESv3 android jnigraphics log)
include(EmbeddedFonts.cmake)
