
#include "chat_server.hpp"
#include <iostream>
using namespace std;

int main()
{
    EventLoop loop;
    InetAddress listenAddr("127.0.0.1",8888);
    ChatServer server(&loop,listenAddr,"ChatServer");
    server.setThreadNum(4);
    server.start();
    return 0;
}