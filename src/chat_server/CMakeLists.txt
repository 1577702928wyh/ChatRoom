

#配置头文件搜素路径
#include_directories()

#配置库文件搜素路径
#link_directories()

#设置需要编译的源文件
#set(SRC_LIST ./muduo_server.cpp)
#把指定路径下的所有.cpp文件添加到SRC_LIST变量中(包括递归遍历深层的文件)
file(GLOB_RECURSE SRC_LIST *.cpp)
#设置生成可执行文件
add_executable(server ${SRC_LIST})
#设置生成可执行文件时需要链接的库文件
target_link_libraries(server muduo_net muduo_base mysqlclient pthread)

#设置生成可执行文件存储的路径:PROJECT_SOURCE_DIR表示当前项目的根目录(code)
#set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)