#ifndef PUBLIC_HPP
#define PUBLIC_HPP

//公共文件:server和service都需要使用的文件
enum EnMsgType
{
    LOGIN_MSG=1,//登录消息
    LOGIN_MSG_ACK,
    REG_MSG,//注册消息
    REG_MSG_ACK,//注册消息应答
};

#endif