#ifndef USERMODEL_HPP

#define USERMODEL_HPP
#include "user.hpp"
//users表的操作类,用于将数据层和业务层操作解耦
class UserModel
{
public:
    //插入数据
    bool insert(User &user);
    //查询数据
    User query(int id);
    //更改状态数据
    bool update_state(User &user);
};
#endif