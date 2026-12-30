#ifndef DB_HPP
#define DB_HPP

#include <string>
#include <mysql/mysql.h>
#include <muduo/base/Logging.h>

using namespace std;

//数据库配置信息
static string server = "127.0.0.1";
static string user = "root";
static string password = "123456";
static string dbname = "chat_db";

//数据库操作类

class MySQL
{
public:
    //初始化数据库连接
    MySQL()
    {
        _conn = mysql_init(nullptr);
    }
    //断开数据库连接
    ~MySQL()
    {
        if(_conn != nullptr)
        {
            mysql_close(_conn);
        }
    }
    //连接数据库
    bool Connect()
    {
        MYSQL *p=mysql_real_connect(_conn,server.c_str(),user.c_str(),password.c_str(),dbname.c_str(),3306,nullptr,0);
        if(p != nullptr)
        {
            // C/C++默认编码格式是ASCII，不支持中文，通过该命令将MySQL默认字符格式改为gbk
            mysql_query(_conn,"set names gbk");
            LOG_INFO << "Connect MySQL success";
        }
        else
        {
            LOG_INFO <<"Connect MySQL fail!";
        }
        return p;
    }
    //更新数据库
    bool update(string sql)
    {
        //mysql_query成功时返回0
        if(mysql_query(_conn,sql.c_str()))
        {
            LOG_INFO << __FILE__ <<":"<< __LINE__ <<":"<< sql <<"更新失败!";
            return false;
        }
        return true;
    }
    //查询数据库
    MYSQL_RES *query(string sql)
    {
        if(mysql_query(_conn,sql.c_str()))
        {
            LOG_INFO << __FILE__ <<":"<< __LINE__ <<":"<< sql <<"更新失败!";
            return nullptr;
        }
        return mysql_use_result(_conn);
    }
    //获取MySQL连接
    MYSQL * get_connect()
    {
        return _conn;
    }
private:
    MYSQL *_conn;
};

#endif