#include "chat_server.hpp"

ChatServer::ChatServer(EventLoop *loop,const InetAddress &listenAddr,const string &nameArg):
    _server(loop,listenAddr,nameArg),
    _loop(loop)
    {
        _server.setConnectionCallback(std::bind(&ChatServer::onConnection,this,std::placeholders::_1));
        _server.setMessageCallback(std::bind(&ChatServer::onMessage,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3));
    };

void ChatServer::setThreadNum(int numThreads)
{
    _server.setThreadNum(numThreads);
};

void ChatServer::start()
{
    _server.start();
    _loop->loop();
};

