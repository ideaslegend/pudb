#pragma once
#include "CKingBaseDb.h"
#include "Common.h"




CKingBaseDb::CKingBaseDb()
{
    this->SetDbCurrentType(DB_TYPE::TYPE_KING_BASE_DB);
    conn = nullptr;
}
CKingBaseDb::~CKingBaseDb()
{
    
    if (conn)
    {
        KCIConnectionDestory(conn);
    }
    conn = nullptr;
}


bool CKingBaseDb::InitDB(string host, int port, string user, string pwd, string dbname)
{
    const char* conninfo = nullptr;
    
	string conninfo_str = "hostaddr=" + host + " port=" + std::to_string(port) + " user=" + user + " dbname=" + dbname + " password=" + pwd;

	conninfo = conninfo_str.c_str();    
	bool ret = true;

    conn = KCIConnectionCreate(conninfo);
    /* 检查看后端连接是否成功建立 */
    if (KCIConnectionGetStatus(conn) != CONNECTION_OK)
    {
        global_logger->info(GetErrMsg());

        ret = false;
    }
   
	return ret;
}

bool CKingBaseDb::TestDbConnect()
{
	bool res = false;
	string strSql = "SELECT 1";
    KCIResult* resData = KingBaseExecSQL(strSql);

    if (resData)
    {
		std::vector<std::map<string, string>> resInf;
        KingBaseGetValues(resData, resInf);
        if (resInf.size() >  0)
        {
            res = true;
        }
    }

	return res;
}


bool CKingBaseDb::KingBaseCloseDb()
{
    KCIConnectionDestory(conn);
    conn = nullptr;
	return true;
} 


bool CKingBaseDb::ExecSQL(const string& sql)
{
    if (conn == nullptr)
    {
        global_logger->info("Database connection is not initialized,Cannot execute SQL");

        return false;
    }
    KCIResult* res = KCIStatementExecute(conn, sql.c_str());

    KCIExecuteStatus db_status = KCIResultGetStatusCode(res);
    if (db_status == KCIExecuteStatus::EXECUTE_FATAL_ERROR || db_status == KCIExecuteStatus::EXECUTE_NONFATAL_ERROR)
    {
        global_logger->info(GetErrMsg());

        KCIResultDealloc(res);
        return false;
    }
    return true;
}

KCIResult* CKingBaseDb::KingBaseExecSQL(const string& sql)
{
    if (conn == nullptr)
    {
        global_logger->info("Database connection is not initialized,Cannot execute SQL");
       
        return nullptr;
    }
    KCIResult* res = KCIStatementExecute(conn, sql.c_str());

    KCIExecuteStatus db_status = KCIResultGetStatusCode(res);
    if (db_status == KCIExecuteStatus::EXECUTE_FATAL_ERROR || db_status == KCIExecuteStatus::EXECUTE_NONFATAL_ERROR)
    {
        global_logger->info(GetErrMsg());
        
        KCIResultDealloc(res);
		return nullptr;
    }

    KB_CheckResHasData(res);
	return res;
}

void CKingBaseDb::KingBaseGetValues(KCIResult* res, std::vector<std::map<string, string>>& data)
{
    int row_num = KCIResultGetRowCount(res); // 获取行数
    for (int i = 0; i < row_num; i++)
    {
        int col_num = KCIResultGetColumnCount(res); // 获取列数
        int isBin =KCIResultGetColumnFormat(res, i);
        
        std::map<string, string> datamap;
        for (int j = 0; j < col_num; j++)
        {
            
            auto name = make_shared<char*>(KCIResultGetColumnName(res, j));
            auto value = make_shared<char*>(KCIResultGetColumnValue(res, i, j));
            int type = KCIResultGetColumnFormat(res, j);
            int length = KCIResultGetColumnValueLength(res, i, j);
            std::string strName(*name);
            std::string blob_data(*value, length);
            datamap[*name] = blob_data;
        }
        data.emplace_back(datamap);
    }
    KCIResultDealloc(res);
    return ;
}

void CKingBaseDb::KingBaseFreeResult(KCIResult* result)
{
    return	KCIResultDealloc(result);
}

bool CKingBaseDb::KB_CheckResHasData(KCIResult* res)
{
	bool ret = false;
    int row_num = KCIResultGetRowCount(res);
    if (row_num > 0)
    {
		ret = true;
    }
	return ret;
}
KCIResult* CKingBaseDb::KingBaseExecSqlBlobData(const string& sql, char* bolbData, int& blobSize)
{
    KCIResult* res = nullptr;
    if (conn == nullptr)
    {
        global_logger->info("Database connection is not initialized,Cannot execute SQL");
        return nullptr;
    }

    res = KCIStatementPrepare(conn, "SpdbBlobSQL", sql.c_str(), 1, NULL);
    if (KCIResultGetStatusCode(res) != EXECUTE_COMMAND_OK)
    {
        global_logger->info(GetErrMsg());
        KCIResultDealloc(res);
        return nullptr;
    }


    KCIResultDealloc(res);

	/*size_t escapeSize = 0;
    unsigned char* escapeData = KCIEscapeByteaEx(conn, (unsigned char*)bolbData, blobSize, &escapeSize);*/

	char* escapedBlob = reinterpret_cast<char*>(bolbData);
    char* paramVals[1] = { escapedBlob };
    int paramFormats[1] = { 1 };
    int paramLengths[1] = { blobSize };
    res = KCIStatementExecutePrepared_ext(conn, "SpdbBlobSQL", 1, paramVals,paramLengths, paramFormats, 0, 1);

    if (KCIResultGetStatusCode(res) != EXECUTE_COMMAND_OK)
    {
        global_logger->info(GetErrMsg());
        KCIResultDealloc(res);
        return nullptr;
    }

    
	return res;
}

std::string CKingBaseDb::GetErrMsg()
{
    char* chRes = KCIConnectionGetLastError(conn);

    string strRes = EncodingConverter::utf8_to_gbk(chRes);

	return strRes;
}




int CKingBaseDb::KingBaseQueryMultipleSQL(const std::string& SQL, std::map<string, std::vector<std::map<string, string>>>& resData)
{
    std::vector<std::string> strSQLs;

    strSQLs = StringUtils::splitSqlStatements(SQL);

    int resNumber = 0;

    for (size_t i = 0; i < strSQLs.size(); i++)
    {
        KCIResult* res = KingBaseExecSQL(strSQLs[i]);
        if (res)
        {
            std::vector<std::map<string, string>> tableData;
            KingBaseGetValues(res, tableData);
            resData["Result " + std::to_string(i + 1)] = tableData;
        }
        else
        {
            resNumber++;
        }
       
    }
    return resNumber;
}