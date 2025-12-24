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
        ${CMAKE_SOURCE_DIR}/common_libs/app_packaging/include
        ${CMAKE_SOURCE_DIR}/third_party/nlohmann_json/include
)

# 指定库搜索路径
target_link_libraries(mainapp PRIVATE 
                    example_lib 
                    imx6ull_drive_lib
                    #app_packaging_lib
                    pthread)
