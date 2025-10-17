#pragma once
#include "CMySqlDB.h"
#include "DefStrcut.h"

CMySqlDB::CMySqlDB()
{
	this->SetDbCurrentType(DB_TYPE::TYPE_MYSQL_DB);
	row = nullptr;
	field = nullptr;
	
	mysql = mysql_init(NULL);
	if (mysql == NULL)
	{
		cout << "Error: " << mysql_error(mysql);
		exit(-1);
	}
}

CMySqlDB::~CMySqlDB()
{
	if (!mysql)
	{
		mysql_close(mysql);
		mysql = nullptr;
	}
}

bool CMySqlDB::InitDB(string host, int port, string user, string pwd, string dbname)
{
	/*连接数据库*/
	if (!mysql_real_connect(mysql, host.c_str(), user.c_str(), pwd.c_str(), dbname.c_str(), port, NULL, CLIENT_MULTI_STATEMENTS)) {
		cout << "connect failed: " << mysql_error(mysql);
		return false;
	}
	return true;
}

bool CMySqlDB::TestDbConnect()
{
	bool res = false;
	string strSql = "SELECT 1";
	std::vector<std::map<string, string>> resData;
	QuerySQL(strSql, resData);
	if (resData.size() > 0)
	{
		res = true;
	}
	return res;	
}

bool CMySqlDB::OnlyExecSQL(const string& sql)
{
	if (mysql_real_query(mysql, sql.c_str(), static_cast<unsigned long>(sql.size()))) {
		global_logger->info(mysql_error(mysql));
		return false;
	}
	return true;
}

MYSQL_RES* CMySqlDB::ExecSQL(string sql)
{
	/*执行失败*/
	if (mysql_real_query(mysql, sql.c_str(),static_cast<unsigned long>(sql.size()))) {
		global_logger->info(mysql_error(mysql));
		return nullptr;
	}
	else {
		/*获取结果集*/
		MYSQL_RES* result = mysql_store_result(mysql);
		if (result) {
			return result;
		}
		else
		{
			unsigned int count = mysql_field_count(mysql);
			if (count == 0)
			{
				// query does not return data
				// (it was not a SELECT)
				//num_rows = mysql_affected_rows(mysql);
				return nullptr;
			}
			else
			{
				global_logger->info(mysql_error(mysql));
			}
		}
		

		
	}
	return nullptr;
}

int CMySqlDB::QuerySQL(const string& sql, std::vector<std::map<string, string>>& resData)
{
	if (sql.empty())
	{
		return 1;
	}

	MYSQL_RES* result = ExecSQL(sql);
	if (result)
	{
		GetResultDataAndFree(result, resData);
	}
	else
	{
		return 2;
	}
	return 0;
}
int CMySqlDB::QuerySQL(const string& sql, std::map<string,std::vector<std::map<string, string>>>& resData)
{
	if (sql.empty())
	{
		return 1;
	}
	
	//MYSQL_RES* result = ExecSQL(sql);
	int status  = mysql_query(mysql, sql.c_str());
	if (status)
	{
		return 2;
	}
	int resNumber = 0;
	do
	{
		resNumber++;
		MYSQL_RES * result = mysql_store_result(mysql);
		if (result)
		{
			std::vector<std::map<string, string>> vecData;
			MYSQL_ROW row;
			unsigned int num_fields = mysql_num_fields(result);
			UINT64 num_rows = mysql_num_rows(result);
			while ((row = mysql_fetch_row(result))) 
			{
				std::map<std::string, std::string> row_data;
				unsigned long* lengths = mysql_fetch_lengths(result);

				for (unsigned int i = 0; i < num_fields; ++i) {

					MYSQL_FIELD* field = mysql_fetch_field_direct(result, i);
					string blob_data(row[i], lengths[i]);
					string name = (field->name);
					row_data[name] = blob_data;
				}
				vecData.emplace_back(row_data);
			}
			resData[string("result ") + std::to_string(resNumber)] = vecData;
			mysql_free_result(result);
		}
		else
		{
			if (mysql_field_count(mysql) == 0)
			{
				printf("%lld rows affected\n",mysql_affected_rows(mysql));
			}
			else  /* some error occurred */
			{
				printf("Could not retrieve result set\n");
				break;
			}
		}

	} while (mysql_next_result(mysql) == 0);
	
	
	return 0;

}

int CMySqlDB::GetResultDataAndFree(MYSQL_RES* RES, std::vector<std::map<string, string>>& resData)
{
	if (RES == nullptr)
	{
		return 1;
	}	

	int num_fields = mysql_num_fields(RES);
	MYSQL_ROW row;

	while ((row = mysql_fetch_row(RES))) 
	{
		std::map<std::string, std::string> row_data;
		
		unsigned long* lengths = mysql_fetch_lengths(RES);
		for (int i = 0; i < num_fields; ++i) 
		{
			MYSQL_FIELD* field = mysql_fetch_field_direct(RES, i);
			string blob_data(row[i], lengths[i]);
			string name = (field->name);
			row_data[name] = blob_data;
		}
		resData.emplace_back(std::move(row_data));
	}
	mysql_free_result(RES);
	return 0;
}

void CMySqlDB::FreeResult(MYSQL_RES* result)
{
	mysql_free_result(result);
	result = nullptr;
}
void CMySqlDB::Close()
{
	if (!mysql)
	{
		mysql_close(mysql);
		mysql = nullptr;
	}
}
