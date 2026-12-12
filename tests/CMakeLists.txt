cmake_minimum_required(VERSION 3.20)
project(SamsaraTests LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(NATIVE "../menu/src/main/cpp")
set(IMGUI "${NATIVE}/third_party/imgui")
add_executable(ui_check UiCheck.cpp
    ${IMGUI}/imgui.cpp ${IMGUI}/imgui_draw.cpp
    ${IMGUI}/imgui_tables.cpp ${IMGUI}/imgui_widgets.cpp)
target_include_directories(ui_check PRIVATE ${NATIVE} ${IMGUI})
enable_testing()
add_test(NAME interaction COMMAND ui_check)

add_test(NAME context_recreation COMMAND ui_check --clock-repro)
