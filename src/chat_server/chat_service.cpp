#include "chat_service.hpp"
#include "db.hpp"
#include <muduo/base/Logging.h>


 //处理登录业务
void ChatService::login(const TcpConnectionPtr &conn,json &js,Timestamp time)
{
    int id=js["id"];
    string pwd=js["password"];

    User user=_userModel.query(id);
    if(user.getId()==id && user.getPassword()==pwd)
    {
        //该用户已在线时
        if(user.getState()=="online")
        {
            json response;
            response["msgid"]=LOGIN_MSG_ACK;
            response["error"]=2;
            response["errmsg"]="该账号已被登陆";
            conn->send(response.dump());   
            
        }
        //登入成功
        else
        {   
            {
                //此时存在多人同时登入同一账号的竞争状态，需保证线程安全
                lock_guard<mutex> lock(_connMutex);
                __userConnMap.insert({id,conn});
            }
            //修改用户状态并写回数据库
            user.setState("online");
            _userModel.update_state(user);

            json response;
            response["msgid"]=LOGIN_MSG_ACK;
            response["error"]=0;
            response["id"]=user.getId();
            response["name"]=user.getName();

            //读取用户的离线消息并发给登入用户
            vector<string> vec=_offlineMsgModel.query(user.getId());
            if(!vec.empty())
            {
                response["offline_msg"]=vec;
                //读取完用户的离线消息后把服务器中存储的离线消息删除
                _offlineMsgModel.remove(user.getId());
            }

            conn->send(response.dump());

        }
    }
    //用户不存在    
    else
    {
        json response;
        response["msgid"]=LOGIN_MSG_ACK;
        response["error"]=1;
        response["errmsg"]="用户名或密码错误";
        conn->send(response.dump());
    }

}

//处理注册业务
void ChatService::reg(const TcpConnectionPtr &conn,json &js,Timestamp time)
{
    //获取客户端注册业务传过来的用户姓名与密码
    string name=js["name"];
    string password=js["password"];
    //生成对应user，并插入数据库
    User user;
    user.setName(name);
    user.setPassword(password);
    bool state=_userModel.insert(user);
    if(state)
    {
        json response;
        response["msgid"]=REG_MSG_ACK;
        response["error"]=0;
        response["id"]=user.getId();
        //将response发送回去
        conn->send(response.dump());
    }
    else
    {
        json response;
        response["msgid"]=REG_MSG_ACK;
        response["error"]=1;
        response["errormsg"]="register error";

        conn->send(response.dump());
    }
}
//获取消息对应的处理器
Handler ChatService::getHandler(int msgid)
{
    //记录错误日志，msgid没有对应的事件处理回调
    if(auto it=_msgHandlerMap.find(msgid) ==_msgHandlerMap.end())
    {
        LOG_ERROR<<"msgid:"<<msgid<<"can not find handler!";
        return nullptr;
    }
    else
    {
        return _msgHandlerMap[msgid];   
    }
}
//处理客户端异常离线
void ChatService::cliet_close_expection(const TcpConnectionPtr &conn)
{
    User user;
    {
        //防止其他线程修改在线用户表
        lock_guard<mutex> lock(_connMutex);
        for(auto it=__userConnMap.begin();it!=__userConnMap.end();it++)
        {
            if(it->second==conn)
            {
                user.setId(it->first);
                //删除在线用户表中it指向的元素
                __userConnMap.erase(it);
                break;
            }
        }
    }
    if(user.getId()!=-1)
    {
        //更新用户状态
        user.setState("offline");
        _userModel.update_state(user);
    }
}
//处理客户端一对一通信
void ChatService::one_to_one_chat(const TcpConnectionPtr &conn,json &js,Timestamp time)
{
    int target_id=js["to"].get<int>();
    {
        lock_guard<mutex> lock(_connMutex);
        auto it = __userConnMap.find(target_id);
        //当目标id在线时
        if(it!=__userConnMap.end())
        {
            //服务器转发消息
            it->second->send(js.dump());
            return;
        }
    }
    //当目标用户离线时
    _offlineMsgModel.insert(target_id,js.dump());
}
//解决因服务器异常关闭导致在线用户状态无法正常设置为离线
void ChatService::reset()
{
    char sql[1024]="update users set state='offline' where state='online'";
    MySQL mysql;
    if(mysql.Connect())
    {
        mysql.update(sql);
    }
}
//获取单例对象的接口函数
ChatService* ChatService::instance()
{
    static ChatService service;
    return &service;
}

//单例模式的构造函数
ChatService::ChatService()
{
    //注册消息以及对应的Handler回调操作
    _msgHandlerMap.insert({LOGIN_MSG,bind(&ChatService::login,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3)});
    _msgHandlerMap.insert({REG_MSG,bind(&ChatService::reg,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3)});
    _msgHandlerMap.insert({OTO_MSG,bind(&ChatService::one_to_one_chat,this,std::placeholders::_1,std::placeholders::_2,std::placeholders::_3)});
}