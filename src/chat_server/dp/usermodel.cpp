#include "usermodel.hpp"
#include "db.hpp"
#include <iostream>

using namespace std;

bool UserModel::insert(User &user)
{
    //1.组装sql语句
    char sql[1024]={0};
    sprintf(sql,"insert into users(name,password,state) value('%s','%s','%s')",user.getName().c_str(),user.getPassword().c_str(),user.getState().c_str());

    //2.构建mysql对象
    MySQL mysql;
    if(mysql.Connect())
    {
        if(mysql.update(sql))
        {
            user.setId(mysql_insert_id(mysql.get_connect()));
            LOG_INFO <<"MySQL insert success!";
        }
        else
        {
            LOG_INFO <<"insert fail!";
            return false;
        }
    }
    return true;
}

User UserModel::query(int id)
{
    char sql[1024]={0};
    sprintf(sql,"select * from users where id='%d'",id);

    MySQL mysql;
    if(mysql.Connect())
    {
        MYSQL_RES *res=mysql.query(sql);
        if(res)
        {
            MYSQL_ROW row=mysql_fetch_row(res);
            if(row)
            {
                User user;
                user.setId(atoi(row[0]));
                user.setName(row[1]);
                user.setPassword(row[2]);
                user.setState(row[3]);
                //释放row的内存资源
                mysql_free_result(res);
                return user;
            }
        }
    }
    return User();
}

bool UserModel::update_state(User &user)
{
    char sql[1024]={0};
    sprintf(sql,"update users set state='%s' where id='%d'",user.getState().c_str(),user.getId());

    MySQL mysql;
    if(mysql.Connect())
    {
        if(mysql.update(sql))
        {
            return true;
        }
        return false;
    }
    return false;
}