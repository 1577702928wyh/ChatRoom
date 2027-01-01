
#include "chat_server.hpp"
#include "chat_service.hpp"
#include <iostream>
#include <signal.h>
using namespace std;

void resetHandler(int)
{
    ChatService::instance()->reset();
    exit(0);
}

int main()
{
    signal(SIGINT,resetHandler);
    EventLoop loop;
    InetAddress listenAddr("127.0.0.1",8888);
    ChatServer server(&loop,listenAddr,"ChatServer");
    server.setThreadNum(4);
    server.start();
    return 0;
}