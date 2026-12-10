cmake_minimum_required(VERSION 3.20)

project(MagicEvolution_TestingGround LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 依赖全部由 vcpkg 清单模式提供，见 vcpkg.json
find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window Audio System)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/core/platform.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        src
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        SFML::Graphics
        SFML::Window
        SFML::Audio
        SFML::System
)

# 交叉编译产物需在干净的 Windows 上直接运行：静态链接 libstdc++/libgcc/libwinpthread
if(MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()
