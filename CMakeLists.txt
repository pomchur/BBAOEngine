# CMake File For BBAOEngine
# Uncomment The ImGui Stuff If You're Using It.

cmake_minimum_required(VERSION 3.20)
project(AppName)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(${PROJECT_NAME}
        src/main.cpp
        #imgui/imgui.cpp
        #imgui/imgui_demo.cpp
        #imgui/imgui_draw.cpp
        #imgui/imgui_tables.cpp
        #imgui/imgui_widgets.cpp
        #imgui/backends/imgui_impl_glfw.cpp
        #imgui/backends/imgui_impl_opengl3.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        #${CMAKE_CURRENT_SOURCE_DIR}/imgui
        #${CMAKE_CURRENT_SOURCE_DIR}/imgui/backends
)

find_package(glfw3 REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glm REQUIRED)
find_package(box2d REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
        OpenGL::GL
        GLEW::GLEW
        glfw
        glm::glm
        box2d::box2d
)
