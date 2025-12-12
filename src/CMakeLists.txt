# 收集源文件
file(GLOB_RECURSE SOURCES 
    "*.cpp"
    "*.c"
)

# 创建可执行文件
add_executable(mainapp ${SOURCES})

# 指定头文件搜索路径
target_include_directories(mainapp
    PRIVATE 
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/common_libs/imx6ull_drive/include
)

# 链接第三方库和通用库
target_link_libraries(mainapp PRIVATE 
                    example_lib 
                    imx6ull_drive_lib)
