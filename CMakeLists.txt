cmake_minimum_required(VERSION 3.20)

project(MagicEvolution_TestingGround LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 依赖全部由 vcpkg 清单模式提供，见 vcpkg.json
find_package(Boost CONFIG REQUIRED)
find_package(SFML 3 CONFIG REQUIRED COMPONENTS Graphics Window Audio System)

add_executable(${PROJECT_NAME}
    src/main.cpp
    src/core/font.cpp
    src/core/platform.cpp
)

target_include_directories(${PROJECT_NAME}
    PRIVATE
        src
)

# boost::dll 对外用 std::filesystem::path 而不是 boost::filesystem::path，
# 这样不需要链接 boost_filesystem 的编译产物。
target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        BOOST_DLL_USE_STD_FS=1
)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Boost::headers
        SFML::Graphics
        SFML::Window
        SFML::Audio
        SFML::System
)

# 资源随可执行文件分发：运行时按 exe 路径复制 assets/ 目录。
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/assets"
    COMMENT "复制 assets/ 到可执行文件所在目录"
)

# 交叉编译产物需在干净的 Windows 上直接运行：静态链接 libstdc++/libgcc/libwinpthread
if(MINGW)
    target_link_options(${PROJECT_NAME} PRIVATE -static)
endif()
