# The second way to build beside Fluensia.sln:
#   cmake -S . -B build/cmake -A x64
#   cmake --build build/cmake --config Release
cmake_minimum_required(VERSION 3.21)
project(Fluensia LANGUAGES CXX RC)
if(NOT MSVC)
    message(FATAL_ERROR "Build with the C++ compiler of Visual Studio 2022 or newer.")
endif()
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")     # the program starts on a PC without the C++ runtime

add_library(imgui STATIC
    thirdparty/imgui/imgui.cpp
    thirdparty/imgui/imgui_draw.cpp
    thirdparty/imgui/imgui_impl_dx11.cpp
    thirdparty/imgui/imgui_impl_win32.cpp
    thirdparty/imgui/imgui_tables.cpp
    thirdparty/imgui/imgui_widgets.cpp)
target_include_directories(imgui PUBLIC thirdparty/imgui)
target_compile_options(imgui PRIVATE /MP)

add_executable(Fluensia WIN32
    framework/main.cpp
    framework/helpers/account.cpp
    framework/helpers/clouds.cpp
    framework/helpers/clouds_data.cpp
    framework/helpers/configs.cpp
    framework/helpers/finder.cpp
    framework/helpers/games.cpp
    framework/helpers/help.cpp
    framework/helpers/hud.cpp
    framework/helpers/launcher.cpp
    framework/gui.cpp
    framework/helpers/options.cpp
    framework/helpers/pane.cpp
    framework/helpers/pictures.cpp
    framework/helpers/players.cpp
    framework/helpers/posters.cpp
    framework/helpers/quick.cpp
    framework/widgets/rows.cpp
    framework/helpers/settings.cpp
    framework/helpers/signin.cpp
    framework/helpers/skin_editor.cpp
    framework/helpers/skins_parts.cpp
    framework/helpers/sky.cpp
    framework/helpers/updates.cpp
    framework/helpers/workshop.cpp
    framework/helpers/world.cpp
    framework/widgets/controls.cpp
    framework/widgets/faces.cpp
    framework/widgets/launcher_controls.cpp
    framework/widgets/picker.cpp
    framework/widgets/workshop_parts.cpp
    framework/settings/content.cpp
    framework/settings/look.cpp
    framework/settings/menu_words.cpp
    framework/settings/skins.cpp
    framework/settings/words.cpp
    framework/settings/workshop_content.cpp
    framework/helpers/figure.cpp
    framework/helpers/finish.cpp
    framework/helpers/hands.cpp
    framework/helpers/skins_gallery.cpp
    framework/helpers/host.cpp
    framework/helpers/gpu.cpp
    framework/helpers/scene.cpp
    framework/helpers/canvas.cpp
    framework/helpers/kern.cpp
    framework/helpers/shape.cpp
    framework/data/workshop.rc
    framework/data/sky.rc
    framework/data/skins.rc
    framework/data/posters.rc
    framework/data/pictures.rc
    framework/data/pages.rc
    framework/data/menu.rc
    framework/data/launcher.rc
    framework/data/app.rc)
target_include_directories(Fluensia PRIVATE framework framework/headers framework/settings framework/data framework/data/fonts)
target_compile_definitions(Fluensia PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN UNICODE _UNICODE)
target_compile_options(Fluensia PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/utf-8> $<$<COMPILE_LANGUAGE:CXX>:/W4> $<$<COMPILE_LANGUAGE:CXX>:/MP>)
target_link_libraries(Fluensia PRIVATE imgui d3d11 dxgi d3dcompiler dcomp dwmapi windowscodecs ole32 shell32)
set_target_properties(Fluensia PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/bin/$<CONFIG>")
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT Fluensia)

# fonts, pictures and shaders are part of the program: a change of them builds it again
file(GLOB_RECURSE embedded CONFIGURE_DEPENDS framework/data/*)
list(FILTER embedded EXCLUDE REGEX "\\.rc$")
set_source_files_properties(framework/data/workshop.rc framework/data/sky.rc framework/data/skins.rc framework/data/posters.rc framework/data/pictures.rc framework/data/pages.rc framework/data/menu.rc framework/data/launcher.rc framework/data/app.rc PROPERTIES OBJECT_DEPENDS "${embedded}")
