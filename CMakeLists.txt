# 标题
cmake_minimum_required(VERSION 3.10.0)
project(SDLShooter VERSION 0.1.0 LANGUAGES C CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置编译选项
if (MSVC)
    add_compile_options(/W4 /permissive- /utf-8)
    # Debug 模式下启用 Address Sanitizer (需要 VS 2019 16.9+)
    set(CMAKE_MSVC_DEBUG_SANITIZERS ON)
else()
    add_compile_options(-Wall -Wextra -pedantic)
    # Debug 模式下启用 Address Sanitizer
    add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address)
endif()

# 设置编译输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR})

# 查找并载入CMake预设
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_mixer REQUIRED)
find_package(SDL2_ttf REQUIRED)
# 添加可执行文件
set(TARGET ${PROJECT_NAME}-${CMAKE_SYSTEM_NAME})
add_executable(${TARGET}
            "src/main.cpp"
            "src/Game.cpp"
            "src/SceneMain.cpp"
            "src/Scene.cpp"
            "src/SceneTitle.cpp"
            "src/SceneEnd.cpp"
            )

# Windows 下设置为 GUI 应用程序（去掉控制台窗口）
if(WIN32)
    set_target_properties(${TARGET} PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# 链接库
target_link_libraries(${TARGET}
                    ${SDL2_LIBRARIES}
                       SDL2_image::SDL2_image
                       SDL2_mixer::SDL2_mixer
                       SDL2_ttf::SDL2_ttf
                       )