#pragma once
#include <iostream>
#include "PudbFunc.h"
#include "DefStrcut.h"
#include "CMySqlDB.h"
#include "CKingBaseDb.h"
#include "CDaMengDB.h"


//int InitDbINF(string ip, int port, string user, string pwd, string dbname, int type)
//{
//	DbCfg* p_DbCfg = DbCfg::GetInstance();
//
//	std::string strDbtype;
//	DB_TYPE objDbType = p_DbCfg->IntegerToDB_Type(type, strDbtype);
//
//	p_DbCfg->SetDataBaseCfg(ip, port,user,pwd,dbname, objDbType);
//
//	p_DbCfg->InitConnectionPool();
//
//	return 0;
//}
//
//int ExeSQL(const std::string& SQL)
//{
//	DbCfg* p_DbCfg = DbCfg::GetInstance();
//
//	if (p_DbCfg->GetDbType() == DB_TYPE::TYPE_MYSQL_DB)
//	{
//		
//		shared_ptr<CMySqlDB>  p_CMySqlDB = std::dynamic_pointer_cast<CMySqlDB>(p_DbCfg->getConnection());
//		
//		if (p_CMySqlDB)
//		{
//			MYSQL_RES* res = p_CMySqlDB->ExecSQL(SQL);
//
//			if (res)
//			{
//				p_CMySqlDB->FreeResult(res);
//			}
//		}
//	
//	}
//	else if (p_DbCfg->GetDbType() == DB_TYPE::TYPE_KING_BASE_DB)
//	{
//		
//		shared_ptr<CKingBaseDb>  p_CKingBaseDb = std::dynamic_pointer_cast<CKingBaseDb>(p_DbCfg->getConnection());
//
//		if (p_CKingBaseDb)
//		{
//			p_CKingBaseDb->KingBaseExecSQL(SQL);
//		}
//	}
//	else if (p_DbCfg->GetDbType() == DB_TYPE::TYPE_DAMENG_DB)
//	{
//		
//		shared_ptr<CDaMengDB>  p_CDaMengDB = std::dynamic_pointer_cast<CDaMengDB>(p_DbCfg->getConnection());
//		
//		if (p_CDaMengDB)
//		{
//			std::vector<std::map<string, string>> objResData;
//			p_CDaMengDB->ExecSQL(SQL, objResData);
//		}
//
//	}
//	
//	return 0;
//}
//
//
//std::vector<std::map<string, string>> QuerySQL(const std::string& sql)
//{
//	std::vector<std::map<string, string>> resData;
//
//	if (sql.empty())
//	{
//		std::cout << "QuerySQL: SQL query is empty." << std::endl;
//		
//		return resData; 
//	}
//	 
//	DbCfg* p_DbCfg = DbCfg::GetInstance();
//
//	if (p_DbCfg->GetDbType() == DB_TYPE::TYPE_MYSQL_DB)
//	{
//		
//		shared_ptr<CMySqlDB>  p_CMySqlDB = std::dynamic_pointer_cast<CMySqlDB>(p_DbCfg->getConnection());
//		if (p_CMySqlDB)
//		{
//			p_CMySqlDB->QuerySQL(sql, resData);
//		}
//		
//
//	}
//	else if (p_DbCfg->GetDbType() == DB_TYPE::TYPE_KING_BASE_DB)
//	{
//		
//		shared_ptr<CKingBaseDb>  p_CKingBaseDb = std::dynamic_pointer_cast<CKingBaseDb>(p_DbCfg->getConnection());
//		
//		if (p_CKingBaseDb)
//		{
//			KCIResult* res = p_CKingBaseDb->KingBaseExecSQL(sql);
//
//			if (res)
//			{
//				p_CKingBaseDb->KingBaseGetValues(res, resData);
//			}
//		}
//
//	}
//	else if (p_DbCfg->GetDbType() == DB_TYPE::TYPE_DAMENG_DB)
//	{
//		shared_ptr<CDaMengDB>  p_CDaMengDB = std::dynamic_pointer_cast<CDaMengDB>(p_DbCfg->getConnection());
//		
//		if (p_CDaMengDB)
//		{
//			p_CDaMengDB->ExecSQL(sql, resData);
//		}
//		
//	}
//	return resData;
//}
long DPPool_GetConnectionPoolAlivedTime(void* ctx)
{
	try
	{
		DBPoolContext* context = static_cast<DBPoolContext*>(ctx);

		if (!context || !context->pool) return -1;

		return context->pool->GetConnectionPoolAlivedTime();
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
		
	}
	return -1;
}

void* DBPool_CreateContext(DBCONFIG& objDbInf)
{
	try
	{
		DBPoolContext* context = new(std::nothrow) DBPoolContext();
		if (!context)
		{
			return nullptr;
		}
		context->pool  = new DbCfg(objDbInf);

		if (context->pool->TestConnection())
		{
			context->pool->InitConnectionPool();
			return context;
		}
		else
		{
			delete context;
			context = nullptr;
			throw exception("Cann`t Connect To Database!!!  Pool Is Deleted And Return NULL");
		}
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
		return nullptr;
	}
	return nullptr;
}


bool DBPool_TestConnection(void* ctx)
{
	bool  res = false;
	try
	{
		DBPoolContext* context = static_cast<DBPoolContext*>(ctx);
		if (!context || !context->pool)
		{
			return res;
		}

		if (context->pool->TestConnection())
		{
			res = true;
		}
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
		
	}
	return res;
}

void  DBPool_DestroyContext(void* ctx)
{
	try {
		DBPoolContext* context = static_cast<DBPoolContext*>(ctx);

		if (context)
		{
			delete context;
			context = nullptr;
		}
		return;
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
		
	}
	return;
}

// 从上下文获取/释放一个连接句柄
// 返回的 connHandle 需调用 DBPool_ReleaseConnection 归还（释放句柄内存）
void* DBPool_GetConnection(void* ctx)
{
	try
	{
		DBPoolContext* context = static_cast<DBPoolContext*>(ctx);

		if (!context || !context->pool) return nullptr;

		shared_ptr<InterfaceDBClass> sp = context->pool->getConnection();

		if (sp)
		{
			DBConnectionHandle* handle = new(std::nothrow) DBConnectionHandle{ sp };
			return handle;
		}
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
	}
	
	return nullptr;
	
}
void  DBPool_FreeConnection(void* connHandle)
{
	try {
		DBConnectionHandle* handle = static_cast<DBConnectionHandle*>(connHandle);
		delete handle; // shared_ptr 析构会触发归还/销毁逻辑
	}
	catch (...) {
		// no-throw
	}
	return;
}


int DBPool_ExeSQL(void* Handle, const std::string& SQL)
{
	int result = 0;
	try
	{
		DBConnectionHandle* handle = static_cast<DBConnectionHandle*>(Handle);

		if (handle)
		{
			DB_TYPE dbCurrentType = handle->connection->GetDbCurrentType();
			switch (dbCurrentType) {
			case DB_TYPE::TYPE_MYSQL_DB:
			{
				shared_ptr<CMySqlDB> objDb = dynamic_pointer_cast<CMySqlDB>(handle->connection);
				result = objDb->OnlyExecSQL(SQL);
				break;
			}
			case DB_TYPE::TYPE_SQLITE_DB: {
				break;
			}

			case DB_TYPE::TYPE_KING_BASE_DB: {
				shared_ptr<CKingBaseDb> objDb = dynamic_pointer_cast<CKingBaseDb>(handle->connection);
				result = objDb->ExecSQL(SQL);
				break;
			}

			case DB_TYPE::TYPE_DAMENG_DB: {
				shared_ptr<CDaMengDB> objDb = dynamic_pointer_cast<CDaMengDB>(handle->connection);
				std::cout << SQL << endl;
				result = objDb->ExecSQL(SQL);
				break;
			}

			case DB_TYPE::TYPE_ORACLE_DB: {
				break;
			}

			case DB_TYPE::TYPE_POSTGRESQL_DB: {
				break;
			}

			case DB_TYPE::TYPE_SQLSERVER_DB: {
				break;
			}

			case DB_TYPE::TYPE_MONGODB_DB: {
				break;
			}

			case DB_TYPE::TYPE_HIGHGODB_DB: {
				break;
			}

			default: {
				
				break;
			}
			}
		}
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
	}
	return result;
}
std::vector<std::map<string, string>> DBPool_QuerySingleSQL(void* Handle, const std::string& sql)
{
	std::vector<std::map<string, string>> resData;

	try
	{
		DBConnectionHandle* handle = static_cast<DBConnectionHandle*>(Handle);

		if (handle)
		{
			DB_TYPE dbCurrentType = handle->connection->GetDbCurrentType();
			switch (dbCurrentType) {
			case DB_TYPE::TYPE_MYSQL_DB:
			{
				shared_ptr<CMySqlDB> objDb = dynamic_pointer_cast<CMySqlDB>(handle->connection);
				objDb->QuerySQL(sql, resData);
				break;
			}
			case DB_TYPE::TYPE_SQLITE_DB: {
				break;
			}

			case DB_TYPE::TYPE_KING_BASE_DB: {
				shared_ptr<CKingBaseDb> objDb = dynamic_pointer_cast<CKingBaseDb>(handle->connection);
				KCIResult* res = objDb->KingBaseExecSQL(sql);

				if (res)
				{
					objDb->KingBaseGetValues(res, resData);
				}

				break;
			}

			case DB_TYPE::TYPE_DAMENG_DB: {
				shared_ptr<CDaMengDB> objDb = dynamic_pointer_cast<CDaMengDB>(handle->connection);

				objDb->ExecSQL(sql, resData);

				break;
			}

			case DB_TYPE::TYPE_ORACLE_DB: {
				break;
			}

			case DB_TYPE::TYPE_POSTGRESQL_DB: {
				break;
			}

			case DB_TYPE::TYPE_SQLSERVER_DB: {
				break;
			}

			case DB_TYPE::TYPE_MONGODB_DB: {
				break;
			}

			case DB_TYPE::TYPE_HIGHGODB_DB: {
				break;
			}

			default: {

				break;
			}
			}
		}
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
	}

	return resData;
}
std::map<string, std::vector<std::map<string, string>>> DBPool_QueryMultipleSQL(void* Handle,const std::string& sql)
{
	std::map<string, std::vector<std::map<string, string>>> resData;

	try
	{
		DBConnectionHandle* handle = static_cast<DBConnectionHandle*>(Handle);

		if (handle)
		{
			DB_TYPE dbCurrentType = handle->connection->GetDbCurrentType();
			switch (dbCurrentType) {
			case DB_TYPE::TYPE_MYSQL_DB:
			{
				shared_ptr<CMySqlDB> objDb = dynamic_pointer_cast<CMySqlDB>(handle->connection);
				objDb->QuerySQL(sql, resData);
				break;
			}
			case DB_TYPE::TYPE_SQLITE_DB: {
				break;
			}

			case DB_TYPE::TYPE_KING_BASE_DB: {
				shared_ptr<CKingBaseDb> objDb = dynamic_pointer_cast<CKingBaseDb>(handle->connection);
				objDb->KingBaseQueryMultipleSQL(sql, resData);
				break;
			}

			case DB_TYPE::TYPE_DAMENG_DB: {
				shared_ptr<CDaMengDB> objDb = dynamic_pointer_cast<CDaMengDB>(handle->connection);
				objDb->ExecSQL(sql, resData);
				break;
			}

			case DB_TYPE::TYPE_ORACLE_DB: {
				break;
			}

			case DB_TYPE::TYPE_POSTGRESQL_DB: {
				break;
			}

			case DB_TYPE::TYPE_SQLSERVER_DB: {
				break;
			}

			case DB_TYPE::TYPE_MONGODB_DB: {
				break;
			}

			case DB_TYPE::TYPE_HIGHGODB_DB: {
				break;
			}

			default: {

				break;
			}
			}
		}
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
	}

	return resData;
}

// 切换上下文使用的 DB 类型（示例调用全局连接池切换）
int32_t DBPool_SwitchDBType(void* ctx, int32_t newDBType, int32_t waitTimeoutMs /* -1 无限等待 */)
{
	return 2;
}




std::vector<std::map<string, string>> DBPool_GetTableINF(void* Handle, const std::string& TableName)
{
	std::vector<std::map<string, string>> resData;

	try
	{
		if (TableName.empty())
		{
			throw exception("TableName Is Empty");
		}
		DBConnectionHandle* handle = static_cast<DBConnectionHandle*>(Handle);

		if (handle)
		{
			DB_TYPE dbCurrentType = handle->connection->GetDbCurrentType();
			switch (dbCurrentType) {
			case DB_TYPE::TYPE_MYSQL_DB:
			{
				shared_ptr<CMySqlDB> objDb = dynamic_pointer_cast<CMySqlDB>(handle->connection);

				std::ostringstream obuf;
				//obuf << "SELECT TABLE_CATALOG, TABLE_SCHEMA, COLUMN_NAME, DATA_TYPE, IS_NULLABLE, CHARACTER_SET_NAME, COLUMN_TYPE, COLUMN_KEY, COLUMN_DEFAULT, COLUMN_COMMENT FROM information_schema.columns WHERE table_name = '" << TableName << "'";
				obuf << "SELECT TABLE_CATALOG, TABLE_SCHEMA, COLUMN_NAME, DATA_TYPE, IS_NULLABLE, CHARACTER_SET_NAME, COLUMN_TYPE, COLUMN_KEY AS IS_PRIMARY_KEY, COLUMN_DEFAULT, COLUMN_COMMENT,CHARACTER_MAXIMUM_LENGTH,NUMERIC_PRECISION,NUMERIC_SCALE FROM information_schema.columns WHERE table_name = '" << TableName << "'";
				std::string sql = obuf.str();

				objDb->QuerySQL(sql, resData);
				break;
			}
			case DB_TYPE::TYPE_SQLITE_DB: {
				break;
			}

			case DB_TYPE::TYPE_KING_BASE_DB: {
				shared_ptr<CKingBaseDb> objDb = dynamic_pointer_cast<CKingBaseDb>(handle->connection);

				std::ostringstream obuf;
				obuf << "SELECT TABLE_CATALOG, TABLE_SCHEMA, COLUMN_NAME, DATA_TYPE, IS_NULLABLE, CHARACTER_SET_NAME, COLUMN_TYPE, COLUMN_KEY AS IS_PRIMARY_KEY, COLUMN_DEFAULT, COLUMN_COMMENT,CHARACTER_MAXIMUM_LENGTH,NUMERIC_PRECISION,NUMERIC_SCALE FROM information_schema.columns WHERE table_name = '" << TableName << "'";
				std::string sql = obuf.str();

				KCIResult* res = objDb->KingBaseExecSQL(sql);

				if (res)
				{
					objDb->KingBaseGetValues(res, resData);
				}

				break;
			}

			case DB_TYPE::TYPE_DAMENG_DB: {
				shared_ptr<CDaMengDB> objDb = dynamic_pointer_cast<CDaMengDB>(handle->connection);

				std::ostringstream obuf;
				/*obuf << "SELECT a.COLUMN_NAME,a.DATA_TYPE,a.CHAR_COL_DECL_LENGTH,a.CHAR_LENGTH,a.DATA_LENGTH,a.NULLABLE,CASE WHEN c.CONSTRAINT_TYPE = 'P' THEN 'YES' ELSE 'NO' END AS IS_PRIMARY_KEY,d.COMMENTS\ */
				obuf << "SELECT a.COLUMN_NAME,a.DATA_TYPE,a.NULLABLE AS IS_NULLABLE,a.DATA_TYPE AS COLUMN_TYPE,CASE WHEN c.CONSTRAINT_TYPE = 'P' THEN 'YES' ELSE 'NO' END AS IS_PRIMARY_KEY,d.COMMENTS AS COLUMN_COMMENT,A.DATA_DEFAULT AS COLUMN_DEFAULT,a.character_set_name,a.CHAR_LENGTH AS CHARACTER_MAXIMUM_LENGTH\
					FROM USER_TAB_COLUMNS a\
					LEFT JOIN\
					USER_CONS_COLUMNS b ON a.TABLE_NAME = b.TABLE_NAME AND a.COLUMN_NAME = b.COLUMN_NAME\
					LEFT JOIN\
					USER_CONSTRAINTS c ON b.CONSTRAINT_NAME = c.CONSTRAINT_NAME\
					LEFT JOIN\
					DBA_COL_COMMENTS d ON a.TABLE_NAME = D.TABLE_NAME AND a.COLUMN_NAME = d.COLUMN_NAME\
					WHERE\
					a.TABLE_NAME = '" << TableName << "'";
				std::string sql = obuf.str();

				objDb->ExecSQL(sql, resData);

				break;
			}

			case DB_TYPE::TYPE_ORACLE_DB: {
				break;
			}

			case DB_TYPE::TYPE_POSTGRESQL_DB: {
				break;
			}

			case DB_TYPE::TYPE_SQLSERVER_DB: {
				break;
			}

			case DB_TYPE::TYPE_MONGODB_DB: {
				break;
			}

			case DB_TYPE::TYPE_HIGHGODB_DB: {
				break;
			}

			default: {

				break;
			}
			}
		}
		else
		{
			throw exception("The Handle Is Invalid");
		}
	}
	catch (const std::exception& Erro)
	{
		global_logger->error(Erro.what());
	}

	return resData;
}


std::vector<std::map<string, string>> DBPool_GetTableDDLInf(void* Handle, const std::string& DBName, const std::string& SchemaName, const std::string& TableName)
{
	std::vector<std::map<string, string>> resData;

	try
	{
		if (TableName.empty())
		{
			throw exception("TableName Is Empty");
		}
		DBConnectionHandle* handle = static_cast<DBConnectionHandle*>(Handle);

		if (handle)
		{
			DB_TYPE dbCurrentType = handle->connection->GetDbCurrentType();
			switch (dbCurrentType) {
			case DB_TYPE::TYPE_MYSQL_DB:
			{
				shared_ptr<CMySqlDB> objDb = dynamic_pointer_cast<CMySqlDB>(handle->connection);

				std::ostringstream obuf;
				obuf << "SHOW CREATE TABLE " << TableName << "";
				std::string sql = obuf.str();

				objDb->QuerySQL(sql, resData);
				break;
			}
			case DB_TYPE::TYPE_SQLITE_DB: {
				break;
			}

			case DB_TYPE::TYPE_KING_BASE_DB: {
				shared_ptr<CKingBaseDb> objDb = dynamic_pointer_cast<CKingBaseDb>(handle->connection);

				std::string fullTableName = "";
				if (!DBName.empty())
				{
					if (!SchemaName.empty()) 
					{
						fullTableName = DBName + "." + SchemaName + "." + TableName;
					}
					else
					{
						throw exception("SchemaName is null !");
					}
				}
				else
				{
					if (!SchemaName.empty())
					{
						fullTableName = SchemaName + "." + TableName;
					}
					else
					{
						throw exception("SchemaName is null !");
					}
				}

				std::ostringstream obuf;
				obuf << "SHOW CREATE TABLE " << fullTableName << "";
				std::string sql = obuf.str();

				KCIResult* res = objDb->KingBaseExecSQL(sql);

				if (res)
				{
					objDb->KingBaseGetValues(res, resData);
				}

				break;
			}

			case DB_TYPE::TYPE_DAMENG_DB: {
				shared_ptr<CDaMengDB> objDb = dynamic_pointer_cast<CDaMengDB>(handle->connection);
				std::ostringstream CallObuf;
				CallObuf << "select dbms_metadata.get_ddl('TABLE','"<< TableName <<"','"<< SchemaName <<"')";
				std::string callSql = CallObuf.str();
				objDb->ExecSQL(callSql, resData);


				break;
			}

			case DB_TYPE::TYPE_ORACLE_DB: {
				break;
			}

			case DB_TYPE::TYPE_POSTGRESQL_DB: {
				break;
			}

			case DB_TYPE::TYPE_SQLSERVER_DB: {
				break;
			}

			case DB_TYPE::TYPE_MONGODB_DB: {
				break;
			}

			case DB_TYPE::TYPE_HIGHGODB_DB: {
				break;
			}

			default: {

				break;
			}
			}
		}
		else
		{
			throw exception("The Handle Is Invalid");
		}
	}
	catch (const std::exception& Erro)
	{
		global_logger->error(Erro.what());
	}

	return resData;

}

int DbPool_ReConfigConnectionPool(void* ctx, const DBCONFIG& objDbInf)
{
	int res = 0;
	try {
		DBPoolContext* context = static_cast<DBPoolContext*>(ctx);

		if (!context || !context->pool) return -1;

		res = context->pool->UpdateDbConfigAndRebuildConnectionPool(objDbInf);
		
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());

	}
	return res;
}



/// <summary>
/// 以下代码为测试使用
/// 
/// </summary>
/// <param name="res"></param>
/// 


void print_res(const std::vector<std::map<string, string>> res)
{
	for (size_t i = 0; i < res.size(); i++)
	{
		std::cout << "Row " << i + 1 << ":    ";
		for (auto e : res[i]) {
			std::cout << "[" << e.first << "]: [" << e.second << "]    ";
		}
		std::cout << std::endl;
	}
}


void print_res(const std::map<string, std::vector<std::map<string, string>>> res)
{
	for (auto element:res)
	{
		std::cout << "结果集:" << element.first << endl;

		for (size_t i = 0; i < element.second.size(); i++)
		{
			std::cout << "Row " << i + 1 << ":    ";
			for (auto e : element.second[i]) {
				std::cout << "[" << e.first << "]: [" << e.second << "]    ";
			}
			std::cout << std::endl;
		}
	}
	
}


void StressTest(size_t number)
{
	DBCONFIG obDbinf;
	obDbinf.ip = "localhost"; obDbinf.port = 3306; obDbinf.dbname = "spdb"; obDbinf.username = "root"; obDbinf.password = "123456";
	DbCfg* p_DbCfg = new DbCfg(obDbinf);

	clock_t begin = clock();
	for (size_t i = 0; i < number; ++i) 
	{
		if (i < 1)
		{
			char sql[128] = { 0 };
			sprintf(sql, "INSERT INTO dev_to_spb(pid,uid,dev_id,spb_id,level) values('%s','%s','%s','%s',%d)"
				, "32", "96", "test_dev_id", "spb_stress_test", i);
			//ExeSQL(sql);
		}
		else
		{
			p_DbCfg->getConnection();
			
			//p_DbCfg->SetDataBaseCfg("192.168.149.129", 5236, "sysdba", "Lyz1234!", "", DB_TYPE::TYPE_MYSQL_DB);
			//p_DbCfg->switchDBType(DB_TYPE::TYPE_DAMENG_DB,6000);


			char sql[128] = { 0 };
			sprintf(sql, "INSERT INTO DMHR.TT(name) values('%s')"
				, "test_dev_id");
			//ExeSQL(sql);
		}
		

	}
	clock_t end = clock();
	cout <<"压力测试数量：" << number <<"结束，耗时：" << (end - begin) << "ms" << endl;
}

void func1(size_t number = 1)
{
	DBCONFIG obDbinf;
	obDbinf.ip = "localhost"; obDbinf.port = 3306; obDbinf.dbname = "spdb"; obDbinf.username = "root"; obDbinf.password = "123456"; obDbinf.initSize = 10;
	
	void* CTX = DBPool_CreateContext(obDbinf);
	clock_t begin = clock();
	for (size_t i = 0; i < number; i++)
	{
		char sql[128] = { 0 };
		sprintf(sql, "INSERT INTO dev_to_spb(pid,uid,dev_id,spb_id,level) values('%s','%s','%s','%s',%d)"
			, "32", "96", "test_dev_id", "spb_stress_test", i);

		void* handle = DBPool_GetConnection(CTX);

		DBPool_ExeSQL(handle, sql);

		DBPool_FreeConnection(handle);
	}

	DBPool_DestroyContext(CTX);
	clock_t end = clock();
	cout << "MySQL 线程" << (end - begin) << "ms" << endl;
}

void func2(size_t number = 1)
{
	DBCONFIG obDbinf;
	obDbinf.ip = "10.0.18.80"; obDbinf.port = 54321; obDbinf.dbname = "spdb"; obDbinf.username = "system"; obDbinf.password = "123456"; obDbinf.initSize = 10;
	obDbinf.dbType = DB_TYPE::TYPE_KING_BASE_DB;
	
	void* CTX = DBPool_CreateContext(obDbinf);
	clock_t begin = clock();
	for (size_t i = 0; i < number; i++)
	{
		char sql[128] = { 0 };
		sprintf(sql, "INSERT INTO spdb.spdb.dev_to_spb(pid,uid,dev_id,spb_id,spb_level) values('%s','%s','%s','%s',%d)"
			, "32", "96", "test_dev_id", "spb_stress_test", i);
		void* handle = DBPool_GetConnection(CTX);

		DBPool_ExeSQL(handle, sql);
		DBPool_FreeConnection(handle);
	}
	DBPool_DestroyContext(CTX);
	clock_t end = clock();
	cout << "金仓 线程" << (end - begin) << "ms" << endl;
}

void func3(size_t number = 1)
{
	DBCONFIG obDbinf;
	obDbinf.ip = "192.168.149.129"; obDbinf.port = 5236; obDbinf.dbname = ""; obDbinf.username = "sysdba"; obDbinf.password = "Lyz1234!"; obDbinf.initSize = 10;
	obDbinf.dbType = DB_TYPE::TYPE_DAMENG_DB;
	void* CTX = DBPool_CreateContext(obDbinf);
	clock_t begin = clock();
	for (size_t i = 0; i < number; i++)
	{
		char sql[128] = { 0 };
		sprintf(sql, "INSERT INTO DMHR.TT(NAME,TT_LEVEL) values('%s',%d)"
			, "test_dev_id",i);
		void* handle = DBPool_GetConnection(CTX);

		DBPool_ExeSQL(handle, sql);
		DBPool_FreeConnection(handle);
	}
	DBPool_DestroyContext(CTX);
	clock_t end = clock();
	cout<<"DM 线程" << (end - begin) << "ms" << endl;
}
 void funMs()
 {
	 DBCONFIG obDbinf;
	 obDbinf.ip = "10.0.18.80"; obDbinf.port = 3306; obDbinf.dbname = "spdb"; obDbinf.username = "root"; obDbinf.password = "123456"; obDbinf.initSize = 10;

	 void* CTX = DBPool_CreateContext(obDbinf);
	 clock_t begin = clock();
	
	 char sql[128] = { 0 };
	 sprintf(sql, "SELECT * FROM dev_to_spb WHERE ID = 65559;SELECT * FROM dev_to_spb WHERE ID = 65560;");

	 void* handle = DBPool_GetConnection(CTX);

	 std::map<string, std::vector<std::map<string, string>>> data = DBPool_QueryMultipleSQL(handle, sql);

	 print_res(data);
	
	 std::vector<std::map<string, string>> dataads;
	 //dataads = DBPool_QuerySingleSQL(handle, sql);
	 
	 dataads = DBPool_GetTableINF(nullptr, "sql");

	 print_res(dataads);
	 DBPool_FreeConnection(handle);

	 DBPool_DestroyContext(CTX);
	 clock_t end = clock();
	 cout << "MySQL 线程" << (end - begin) << "ms" << endl;
 }

 void funKb()
 {
	 DBCONFIG obDbinf;
	 obDbinf.ip = "10.0.18.80"; obDbinf.port = 54321; obDbinf.dbname = "spdb"; obDbinf.username = "system"; obDbinf.password = "123456"; obDbinf.initSize = 10;
	 obDbinf.dbType = DB_TYPE::TYPE_KING_BASE_DB;

	 void* CTX = DBPool_CreateContext(obDbinf);
	 clock_t begin = clock();
	
	 char sql[128] = { 0 };
	 sprintf(sql, "SELECT * FROM spdb.`spdb`.dev_to_spb WHERE ID = 15378;\
		 SELECT * FROM spdb.`spdb`.dev_to_spb WHERE ID = 15379; ");
	 void* handle = DBPool_GetConnection(CTX);

	 std::map<string, std::vector<std::map<string, string>>> data = DBPool_QueryMultipleSQL(handle, sql);
	 print_res(data);

	 DBPool_FreeConnection(handle);


	 DBPool_DestroyContext(CTX);
	 clock_t end = clock();
	 cout << "金仓 线程" << (end - begin) << "ms" << endl;
 }
 void funDm()
 {
	 DBCONFIG obDbinf;
	 obDbinf.ip = "192.168.149.129"; obDbinf.port = 5236; obDbinf.dbname = ""; obDbinf.username = "sysdba"; obDbinf.password = "Lyz1234!"; obDbinf.initSize = 10;
	 obDbinf.dbType = DB_TYPE::TYPE_DAMENG_DB;
	 void* CTX = DBPool_CreateContext(obDbinf);
	 clock_t begin = clock();

	 char sql[128] = { 0 };
	 //sprintf(sql, "#DESCRIBE \
		// /*\
		//  * chaxunyuju\
		//  */\
		// SELECT * FROM spdb.`spdb`.dev_to_spb WHERE ID = 15378;\
	 //SELECT * FROM spdb.`spdb`.dev_to_spb WHERE ID = 15379;   ");

	 //sprintf(sql, "select dbms_metadata.get_ddl('TABLE','EMPLOYEE','DMHR')");
	 //sprintf(sql, "select * from DMHR.CITY");
	 //sprintf(sql, "INSERT INTO DMHR.CITY(city_id, city_name, region_id) VALUES ('zjk2', '张家口', 3);");
	 sprintf(sql, "INSERT INTO DMHR.JOB (JOB_ID,JOB_TITLE) VALUES(99,'工程师')");
	 void* handle = DBPool_GetConnection(CTX);
	 DBPool_ExeSQL(handle, sql);
	 /*std::vector<std::map<string, string>> singleData = DBPool_QuerySingleSQL(handle, sql);
	 print_res(singleData);*/
	/* std::map<string, std::vector<std::map<string, string>>> data  = DBPool_QueryMultipleSQL(handle, sql);
	 print_res(data);
	 std::vector<std::map<string, string>> DLLdata = DBPool_GetTableDDLInf(handle,"","DMHR","CITY");
	 print_res(DLLdata);*/
	 DBPool_FreeConnection(handle);

	 DBPool_DestroyContext(CTX);
	 clock_t end = clock();
	 cout << "DM 线程" << (end - begin) << "ms" << endl;
 }

 void funUpdateCfg()
 {
	 DBCONFIG obDbinf; 
	 obDbinf.ip = "10.0.18.80";
	 //obDbinf.ip = "localhost";
	 obDbinf.port = 3306; obDbinf.dbname = "spdb"; obDbinf.username = "root"; obDbinf.password = "123456"; obDbinf.initSize = 10;

	 void* CTX = DBPool_CreateContext(obDbinf);

	 char sql[128] = { 0 };
	 sprintf(sql, "SELECT * FROM dev_to_spb WHERE ID = 65559;SELECT * FROM dev_to_spb WHERE ID = 65560;");
	 void* handle = DBPool_GetConnection(CTX);

	 std::map<string, std::vector<std::map<string, string>>> data = DBPool_QueryMultipleSQL(handle, sql);
	 DBPool_FreeConnection(handle);

	
	 obDbinf.ip = "192.168.149.129"; obDbinf.port = 5236; obDbinf.dbname = ""; obDbinf.username = "sysdba"; obDbinf.password = "Lyz1234!"; obDbinf.initSize = 10;
	 obDbinf.dbType = DB_TYPE::TYPE_DAMENG_DB;

	 int a = DbPool_ReConfigConnectionPool(CTX, obDbinf);

	 handle = DBPool_GetConnection(CTX);
	 std::vector<std::map<string, string>> DLLdata = DBPool_GetTableDDLInf(handle, "", "DMHR", "CITY");
	 DBPool_FreeConnection(handle);

	 DBPool_DestroyContext(CTX);
	 std::cout << "sucess" << endl;
 }

int main(int argc, char* argv[])
{
	/*func1(2);
	func2();
	func3();*/
	//Mysql
	//InitDbINF("localhost", 3306, "root", "123456", "spdb", 0);
	//StressTest(2);
	//func1(1);
	//funMs();


	//std::this_thread::sleep_for(std::chrono::seconds(10));
	funDm();
	//funMs();
	//funUpdateCfg();
	
	//funKb();
	//func2(2);
	/*thread t1(func1, 2);
	t1.join();*/
	//t1.detach();

	//thread t2(func2, 2000);
	//t2.join();
	////t2.detach();
	//thread t3(func3, 2000);
	//t3.join();
	////t3.detach();

	system("pause");

	return 0;





	//KingBaseDB
	//InitDbINF("10.0.18.80", 54321, "system", "123456", "spdb", 2);

	//string strSQL = "select * from spdb.spdb.dev_to_spb";
	//DM
	//InitDbINF("192.168.149.129", 5236, "sysdba", "Lyz1234!", "", 3);

	//string strSQL = argv[1];

	//string strSQL = "SELECT `COLUMN_COMMENT`,column_name, data_type,column_type, is_nullable, column_default FROM information_schema.columns WHERE table_name = 'HT_API_LOG'";
	string strSQL = "SELECT  dev_id FROM dev_to_spb WHERE uid = '56';\
		SELECT  dev_id FROM dev_to_spb WHERE uid = '69'";
	//string strSQL = "SELECT COLUMN_NAME, DATA_TYPE, DATA_LENGTH, NULLABLE FROM DBA_TAB_COLUMNS WHERE TABLE_NAME = 'CITY'";
	//string strSQL = "SELECT  * FROM DMHR.CITY WHERE CITY_ID = 'BJ';SELECT  * FROM DMHR.CITY WHERE CITY_ID = 'SJZ';";
	/*string strSQL = "SELECT NAME,ID,DMHR.JOB.JOB_TITLE , salary FROM\
		(SELECT employee_name AS NAME, A.JOB_ID AS ID, salary  from  DMHR.EMPLOYEE  A\
			RIGHT JOIN(select JOB_ID AS JID, JOB_TITLE AS TITLE, MIN_SALARY AS MIN, MAX_SALARY AS MAX from DMHR.JOB WHERE MIN_SALARY > 1900 AND MAX_SALARY < 5100) B\
			ON A.JOB_ID = B.JID) D left join DMHR.JOB ON D.ID = DMHR.JOB.JOB_ID";*/
	//string strSQL = "update DMHR.CITY set city_name = '北京' where city_id = 'BJ';\
		update DMHR.CITY set city_name = '石家庄' where city_id = 'SJZ'; ";
	//string strSQL = "INSERT INTO DMHR.CITY (CITY_ID,CITY_NAME,REGION_ID) VALUES ('HD', '邯郸',9);";
	//std::vector<std::map<string, string>> res1 = QuerySQL(strSQL);
	//print_res(res1);

	//InitDbINF("192.168.149.129", 5236, "sysdba", "Lyz1234!", "", 3);
	//strSQL = "SELECT * FROM DMHR.CITY WHERE CITY_ID = 'BJ'";
	//std::vector<std::map<string, string>> res2 = QuerySQL(strSQL);
	//print_res(res2);
	//system("pause");
	//return 0;
}