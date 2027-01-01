
#ifndef CHAT_SERVICE_HPP
#define CHAT_SERVICE_HPP

#include <unordered_map>
#include <functional>
#include <muduo/net/TcpServer.h>
#include "json.hpp"
#include "user.hpp"
#include "usermodel.hpp"
#include "offline_msg_model.hpp"
#include "public.hpp"
#include <mutex>

using namespace std;
using namespace muduo;
using namespace muduo::net;
using json = nlohmann::json;

using Handler=std::function<void(const TcpConnectionPtr &conn,json &js,Timestamp time)>;
//聊天服务器业务类
class ChatService
{
public:
    //获取单例对象的接口函数
    static ChatService* instance();
    //处理登录业务
    void login(const TcpConnectionPtr &conn,json &js,Timestamp time);
    //处理注册业务
    void reg(const TcpConnectionPtr &conn,json &js,Timestamp time);
    //处理客户端异常离线
    void cliet_close_expection(const TcpConnectionPtr &conn);
    //获取消息对应的处理器
    Handler getHandler(int msgid);
    //处理客户端传来的一对一聊天请求
    void one_to_one_chat(const TcpConnectionPtr &conn,json &js,Timestamp time);
    //解决因服务器异常关闭导致在线用户状态无法正常设置为离线
    void reset();

private:
    //单例模式
    ChatService(const ChatService&)=delete;
    ChatService& operator=(const ChatService&)=delete;
    ChatService();
    //存储消息id和对应的业务处理方法
    unordered_map<int,Handler> _msgHandlerMap;
    //数据库操作对象
    UserModel _userModel;
    //离线消息操作对象
    OfflineMsgModel _offlineMsgModel;
    //管理存储在线用户的通信连接
    unordered_map<int,TcpConnectionPtr> __userConnMap;
    //定义一把互斥锁，用于确保_userConnMap的线程安全
    mutex _connMutex;
};

#endif