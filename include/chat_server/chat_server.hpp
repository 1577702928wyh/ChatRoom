#ifndef CHAT_SERVER_HPP
#define CHAT_SERVER_HPP

#include <string>
#include <muduo/net/TcpServer.h>
#include <muduo/net/EventLoop.h>
#include "chat_service.hpp"
#include "json.hpp"

using namespace std;
using namespace muduo;
using namespace muduo::net;
using json = nlohmann::json;

class ChatServer
{
public:
    ChatServer(EventLoop *loop,const InetAddress &listenAddr,const string &nameArg);

    void setThreadNum(int numThreads);

    void start();
private:
    void onConnection(const TcpConnectionPtr &conn)
    {
        //用户断开连接
        if(!conn->connected())
        {
            //获取ChatService的单例对象，调用处理用户异常断线函数
            ChatService::instance()->cliet_close_expection(conn);
            conn->shutdown();
        }

    }
    
    void onMessage(const TcpConnectionPtr &conn,Buffer *buf,Timestamp time)
    {
        std::string msg(buf->retrieveAllAsString());
        // 处理消息:数据的反序列化
        json j = json::parse(msg);
        // 通过msgid获取相应的业务处理器
        auto msg_handler =ChatService::instance()->getHandler(j["msgid"].get<int>());
        if(msg_handler)
        {
            msg_handler(conn,j,time);
        }
    }

    TcpServer _server;
    EventLoop *_loop;
};


#endif