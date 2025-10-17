#pragma once

#ifndef   MY_H_FILE      
#define   MY_H_FILE 

#include "Logger.h"
class Logger;
extern Logger* global_logger;
#include <string>
using namespace std;

typedef enum db_type {
    // MySQL
    TYPE_MYSQL_DB = 0,
    // SQLite
    TYPE_SQLITE_DB = 1,
    // KingDB
    TYPE_KING_BASE_DB = 2,
    // DaMengDB
	TYPE_DAMENG_DB = 3,
	// OracleDB
	TYPE_ORACLE_DB = 4,
	// PostgreSQL
	TYPE_POSTGRESQL_DB = 5,
	// SQLServer
	TYPE_SQLSERVER_DB = 6,
	// MongoDB
	TYPE_MONGODB_DB = 7,
	// HighGoDB
	TYPE_HIGHGODB_DB = 8,
	// 
}DB_TYPE;


typedef struct DBConfig 
{
	std::string ip, username, password, dbname;
	unsigned short port = 0;
	DB_TYPE dbType = DB_TYPE::TYPE_MYSQL_DB; 
	unsigned int initSize = 1;
	unsigned int maxSize = 20;
	unsigned int maxIdleTime = 300;
	unsigned int connectionTimeout = 60;

	int DB_TypeToInteger(DB_TYPE status)
	{
		switch (status) {
		case DB_TYPE::TYPE_MYSQL_DB:   return 0;
		case DB_TYPE::TYPE_SQLITE_DB:  return 1;
		case DB_TYPE::TYPE_KING_BASE_DB:  return 2;
		case DB_TYPE::TYPE_DAMENG_DB:  return 3;
		case DB_TYPE::TYPE_ORACLE_DB:  return 4;
		case DB_TYPE::TYPE_POSTGRESQL_DB:  return 5;
		case DB_TYPE::TYPE_SQLSERVER_DB:  return 6;
		case DB_TYPE::TYPE_MONGODB_DB:  return 7;
		case DB_TYPE::TYPE_HIGHGODB_DB:  return 8;
		default:               return 0; // 默认值
		}
	}

	DB_TYPE IntegerToDB_Type(int status)
	{
		switch (status){
		case 0:return DB_TYPE::TYPE_MYSQL_DB;
		case 1:return DB_TYPE::TYPE_SQLITE_DB;
		case 2:return DB_TYPE::TYPE_KING_BASE_DB;
		case 3:return DB_TYPE::TYPE_DAMENG_DB;
		case 4:return DB_TYPE::TYPE_ORACLE_DB;
		case 5:return DB_TYPE::TYPE_POSTGRESQL_DB;
		case 6:return DB_TYPE::TYPE_SQLSERVER_DB;
		case 7:return DB_TYPE::TYPE_MONGODB_DB;
		case 8:return DB_TYPE::TYPE_HIGHGODB_DB;
		default:return DB_TYPE::TYPE_MYSQL_DB;
		}
	}
}DBCONFIG,*_PDBCONFIG;

/**
 * 文件编码类型枚举
 */
enum class FileEncoding {
	ASCII,      // 纯ASCII文本
	UTF8,       // UTF-8编码(无BOM)
	UTF8_BOM,   // UTF-8编码(带BOM)
	UTF16_LE,   // UTF-16小端编码
	UTF16_BE,   // UTF-16大端编码
	GBK,        // GBK/GB2312编码(中文ANSI)
	LATIN1,     // ISO-8859-1编码(西欧ANSI)
	UNKNOWN     // 未知编码
};

class InterfaceDBClass
{
public:
	InterfaceDBClass() : _alivetime(clock()), TYPE(DB_TYPE::TYPE_MYSQL_DB) { }
	virtual bool InitDB(string host, int port, string user, string pwd, string dbname) = 0;
	virtual bool TestDbConnect() = 0;
	virtual ~InterfaceDBClass() = default;

	//刷新一下连接的起始的空闲时间点
	void refreshAliveTime() {
		_alivetime = clock();
	}

	//返回存活的时间
	clock_t getAliveTime() const {
		return clock() - _alivetime;
	}
	
	DB_TYPE GetDbCurrentType() { return TYPE; }
	void SetDbCurrentType(DB_TYPE type) { TYPE = type; }
private:
	clock_t _alivetime; //记录进入空闲状态后的起始存活时间

	DB_TYPE TYPE;
};



#endif