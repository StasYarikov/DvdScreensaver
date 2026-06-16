cmake_minimum_required(VERSION 3.16)
project(dvd_screensaver VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

FetchContent_Declare(
        imgui
        GIT_REPOSITORY https://github.com/ocornut/imgui.git
        GIT_TAG        v1.89.9
        GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(imgui)

FetchContent_Declare(
        imgui_sfml_src
        GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
        GIT_TAG        2.6.x
        GIT_SHALLOW    TRUE
)
FetchContent_Populate(imgui_sfml_src)

find_package(OpenGL REQUIRED)

add_library(imgui_lib STATIC
        ${imgui_SOURCE_DIR}/imgui.cpp
        ${imgui_SOURCE_DIR}/imgui_draw.cpp
        ${imgui_SOURCE_DIR}/imgui_tables.cpp
        ${imgui_SOURCE_DIR}/imgui_widgets.cpp
        ${imgui_sfml_src_SOURCE_DIR}/imgui-SFML.cpp
)

target_include_directories(imgui_lib PUBLIC
        ${imgui_SOURCE_DIR}
        ${imgui_sfml_src_SOURCE_DIR}
)

target_link_libraries(imgui_lib PUBLIC
        sfml-graphics
        sfml-window
        sfml-system
        OpenGL::GL
)

set(SOURCES
        src/main.cpp
        src/Config/Config.cpp
        src/Window/AppWindow.cpp
        src/Objects/Drawable/LogoObject.cpp
        src/Objects/Drawable/TextObject.cpp
        src/UI/UIManager.cpp
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/src
        ${imgui_SOURCE_DIR}
        ${imgui_sfml_src_SOURCE_DIR}
        /opt/homebrew/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
        imgui_lib
        sfml-graphics
        sfml-window
        sfml-system
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
        COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/config.ini
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/config.ini
)
