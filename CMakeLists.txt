# 标题
cmake_minimum_required(VERSION 3.10.0)
project(SDLShooter VERSION 0.1.0 LANGUAGES C CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置编译选项
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# 设置编译输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR})

# 查找并载入CMake预设
find_package(SDL2 REQUIRED)
# 添加可执行文件
set(TARGET ${PROJECT_NAME}-${CMAKE_SYSTEM_NAME})
add_executable(${TARGET} main.cpp)
# 链接库
target_link_libraries(${TARGET} SDL2::SDL2 SDL2::SDL2main)