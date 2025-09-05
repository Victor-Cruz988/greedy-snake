cmake_minimum_required(VERSION 3.10)
project(snake)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 指定交叉编译器
set(CMAKE_C_COMPILER arm-linux-gcc)
set(CMAKE_CXX_COMPILER arm-linux-g++)

# 可执行文件输出目录
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)

# 收集 src 目录下所有 .cpp 文件
file(GLOB SRC_FILES "src/*.cpp")

add_executable(main
    main.cpp
    ${SRC_FILES}
)

# 包含头文件目录
include_directories(${PROJECT_SOURCE_DIR}/include)

# 链接线程库
target_link_libraries(main pthread)

#这里是自动上传至开发板的命令，可以根据需要取消注释
# add_custom_command(TARGET main POST_BUILD
#         COMMAND ${CMAKE_COMMAND} -E echo "Uploading to target device..."
#         # 上传主程序和数据
#         COMMAND sshpass -p "1" scp ${EXECUTABLE_OUTPUT_PATH}/main root@172.9.1.151:/home/snake
#         COMMENT "Uploading binary and launching gdbserver on embedded device"
# )