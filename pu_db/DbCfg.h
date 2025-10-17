#pragma once
#include "DefStrcut.h"
#include <string>
#include <map>
#include <queue>
#include <mutex>
#include <atomic>
#include <thread>
#include <memory>
#include <functional>
#include <condition_variable>

/*
* 实现数据库配置和连接池功能模块
*/
using std::string;
using std::queue;
using std::mutex;
using std::atomic_int;
using std::shared_ptr;
using std::condition_variable;

using namespace std;
class DbCfg
{
private:
	//static DbCfg* p_DbCfg;

	string m_ip;
	int m_port;
	string m_username;
	string m_password;
	string m_db;
	DB_TYPE m_dbType; // default is MySQL


	//连接池的连接参数
	int _initSize; //初始连接量 
	int _maxSize; //最大连接量
	int _maxIdleTime; //最大空闲时间
	int _connectionTimeout; //获取连接的超时时间


	//存储已经建立MySQL数据库连接的队列容器
	
	queue<InterfaceDBClass*> _connectionQueue;
	//因为对于queue队列的访问必须是线程安全的
	//因此要使用 C++11 提供的标准线程 API
	mutex _queueMutex; //维护连接队列的线程安全互斥锁

	//因为普通整形int的++操作不是线程安全的，因此我们使用线程安全的atomic_int整形
	atomic_int _connectionCnt; //记录连接所创建的connection连接的总数量

	condition_variable _cv; //设置条件变量，用于连接生产线程和连接消费线程的通信
	
	std::atomic_bool _stop{ false };

	std::thread _producer;
	std::thread _scanner;

	clock_t _start_time;
	
private:
	

	//从配置文件中加载配置项
	//bool loadConfigFile();

	//运行在独立的线程中，专门负责生产新连接
	void produceConnectionTask();

	//扫描超过maxIdleTime时间的空闲连接，进行多余的连接回收
	void scannerConnectionTask();
	
	InterfaceDBClass* createSingleConnection();

	int ReConfigConnectionPool(int waitTimeoutMs);

	void SetDbIP(std::string ip) { m_ip = ip; std::string log_info = "The database IP has been changed to "; log_info += ip; global_logger->info(log_info); return; }
	void SetDbIP(int port) { m_port = port; std::string log_info = "The database Port has been changed to "; log_info += std::to_string(port); global_logger->info(log_info); return; }
	void SetDbUserName(std::string userName) { m_username = userName; std::string log_info = "The database user has been changed to "; log_info += userName; global_logger->info(log_info); return; }
	void SetDbPassword(std::string password) { m_password = password; std::string log_info = "The database password has been changed"; global_logger->info(log_info); return; }
	void SetDbName(std::string dbName) { m_db = dbName; std::string log_info = "The database name has been changed to "; log_info += dbName; global_logger->info(log_info); return; }

	void SetDbType(int type);
	void SetDbType(DB_TYPE type);
public:
	DbCfg(const DBCONFIG &dbCfg);
	~DbCfg();

	// 禁止拷贝和赋值
	DbCfg(const DbCfg&) = delete;
	DbCfg& operator=(const DbCfg&) = delete;

	//static DbCfg* GetInstance();
	//// 释放单实例，进程退出时调用
	//static void DeleteInstance();

	std::string GetDbIP() { return m_ip; }
	int GetDbPort() { return m_port; }
	std::string GetDbUserName() { return m_username; }
	std::string GetDbPwd() { return m_password; }
	std::string GetDbName() { return m_db; }
	DB_TYPE GetDbType() { return m_dbType; }

	int GetDbIntegerType();

	int DB_TypeToInteger(DB_TYPE status);

	DB_TYPE IntegerToDB_Type(int status,std::string& DBTypeName);

	//初始化数据库连接池,返回值为成功初始化并能够连接的个数
	int InitConnectionPool();

	bool TestConnection();

	int FreeConnectionPool();

	//给外部提供接口，从连接池中获取一个可用的空闲连接
	//返回智能指针，通过智能指针自动来管理外部使用完连接的资源释放工作
	shared_ptr<InterfaceDBClass> getConnection();

	int  UpdateDbConfigAndRebuildConnectionPool(const DBCONFIG& dbCfg);

	long GetConnectionPoolAlivedTime() { return clock() - _start_time; }

	//void switchDBType(DB_TYPE newDBType, int waitTimeoutMs = 60);

	
};



