#pragma once
#include <map>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "DefStrcut.h"
using namespace std;
#include <mysql.h>
class CMySqlDB:public InterfaceDBClass
{
public:
	CMySqlDB();
	~CMySqlDB();

	bool InitDB(string host, int port, string user, string pwd, string dbname);

	bool TestDbConnect();

	MYSQL_RES* ExecSQL(string sql);

	bool OnlyExecSQL(const string& sql);

	////执行sql语句，增删改有关二进制BLOB类型的数据
	//bool ExecSqlBlobData(std::string& mysqlSql, char* bolbData, int size);
	////获取列表中 __out
	//
	//void QueryBlob(string field_name, string table_name, string where_clause, std::map<string, string>& datamap);

	int QuerySQL(const string& sql, std::vector<std::map<string, string>>& resData);
	int QuerySQL(const string& sql, std::map<string, std::vector<std::map<string, string>>>& resData);

	int GetResultDataAndFree(MYSQL_RES* RES, std::vector<std::map<string, string>>& resData);

	void FreeResult(MYSQL_RES* result);
	void Close();
private:
	MYSQL* mysql;
	MYSQL_ROW row;
	//MYSQL_RES* result;
	MYSQL_FIELD* field;
public:
	
	
};

