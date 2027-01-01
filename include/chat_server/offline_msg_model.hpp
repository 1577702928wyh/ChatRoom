#ifndef OFFLINE_MSG_MODEL_HPP

#define OFFLINE_MSG_MODEL_HPP

#include <string>
#include <vector>
using namespace std;

class OfflineMsgModel
{
public:
    //存储用户的离线消息
    void insert(int userid,string msg);
    //删除数据库中的离线消息
    void remove(int userid);
    //查询用户的离线消息
    vector<string> query(int userid);
};

#endif