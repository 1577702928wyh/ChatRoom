#vscode自带的CMakeLists.txt模板，必须将CMakeLists.txt放在工程根目录下，否则vscode无法识别
cmake_minimum_required(VERSION 3.0)
project(ChatServer)

set(CMAKE_CXX_FLAGS ${CMAKE_CXX_FLAGS} -g)

#当前项目根目录下的include目录添加到头文件搜索路径中
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/include/chat_server)
include_directories(${PROJECT_SOURCE_DIR}/include/chat_server/db)
include_directories(${PROJECT_SOURCE_DIR}/third_party)

#设置生成可执行文件存储的路径:PROJECT_SOURCE_DIR表示当前项目的根目录(code)
set(EXECUTABLE_OUTPUT_PATH ${PROJECT_SOURCE_DIR}/bin)
#设置生成可执行文件存储的路径:PROJECT_SOURCE_DIR表示当前项目的根目录(code)
#set(BUILD_RPATH ${PROJECT_SOURCE_DIR}/build)

#指定编译的具体子目录
add_subdirectory(${PROJECT_SOURCE_DIR}/src)