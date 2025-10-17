#pragma once
#include "DbCfg.h"
#include "CMySqlDB.h"
#include <map>
#include <iostream>
#include <vector>
using namespace std;


using std::shared_ptr;

// 内部类型，仅在 DLL 内部可见
struct DBPoolContext {
	DbCfg* pool = nullptr;
	clock_t _alive_time;
	DBPoolContext()
	{
		_alive_time = 0;
	}
	~DBPoolContext() {
		if (pool)
		{
			delete pool;  // 自动释放 pool
			pool = nullptr;
		}
	}
};

struct DBConnectionHandle {
	shared_ptr<InterfaceDBClass> connection;
};
 
/*
* 获取连接池存活时长
* 由DBPool_CreateContext创建的指针
* 返回值：成功返回存活毫秒数，失败返回-1；
*/
long DPPool_GetConnectionPoolAlivedTime(void* ctx);

/*
* 连接测试
* DBCONFIG  数据库基本信息
* 返回值：成功返回true，失败返回false
*/
bool DBPool_TestConnection(void* ctx);

/*
* 创建连接池上下文
* DBCONFIG  数据库基本信息
* 返回值：非空的连接池上下文
*/
void* DBPool_CreateContext(DBCONFIG& objDbInf);

/*
* 重新配置连接池
* ctx  由DBPool_CreateContext创建的指针
* objDbInf    连接池信息
* 返回值：
*/
int DbPool_ReConfigConnectionPool(void* ctx, const DBCONFIG& objDbInf);

/*
* 销毁连接池上下文
* ctx  由DBPool_CreateContext创建的指针
* 返回值：
*/
void  DBPool_DestroyContext(void* ctx);

/*
* 从上下文获取一个连接句柄
* ctx  由DBPool_CreateContext创建的指针
* 返回值：非空的连接句柄
*/
void* DBPool_GetConnection(void* ctx);

/*
* 释放归还上下文的一个连接句柄
* ctx  由DBPool_GetConnection创建的连接句柄
* 返回值：
*/
void  DBPool_FreeConnection(void* connHandle);

// 切换上下文使用的 DB 类型（示例调用全局连接池切换）
//int32_t DBPool_SwitchDBType(void* ctx, int32_t newDBType, int32_t waitTimeoutMs /* -1 无限等待 */);

/*
* 执行SQL语句
* Handle  连接句柄
* SQL     执行语句
* 返回值：0 失败   1 成功
*/
int DBPool_ExeSQL(void* Handle,const std::string& SQL);

/*
* 执行SQL语句，返回结果集，支持多个语句
* Handle  连接句柄
* SQL     执行语句
* 返回值：多语句查询结果集合
*/
std::map<string,std::vector<std::map<string, string>>> DBPool_QueryMultipleSQL(void* Handle,const std::string& sql);

/*
* 执行单个SQL语句，返回结果集
* Handle  连接句柄
* SQL     执行语句
* 返回值：多语句查询结果集合
*/
std::vector<std::map<string, string>> DBPool_QuerySingleSQL(void* Handle, const std::string& sql);


/*
* 获取表结构信息
* Handle  连接句柄
* TableName     表名
* 返回值：表结构
*/
std::vector<std::map<string, string>> DBPool_GetTableINF(void* Handle, const std::string& TableName);

/*
* 获取表DDL信息
* Handle  连接句柄
* TableName     表名
* 返回值：表的DDL信息
*/
std::vector<std::map<string, string>> DBPool_GetTableDDLInf(void* Handle, const std::string& DBName, const std::string& SchemaName,const std::string& TableName);



/// <summary>
/// 以下为用于测试的代码
/// </summary>
/// <param name="number"></param>



















//int InitDbINF(string ip, int port, string user, string pwd, string dbname,int type);
///*
//* return 0:成功 1：连接失败
//*/
//int ExeSQL(const std::string& SQL);
//
//std::vector<std::map<string, string>> QuerySQL(const std::string& sql);