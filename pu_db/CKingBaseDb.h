#pragma once
#include "libkci_fe.h"
#include <string>
#include <map>	
#include <vector>
#include "DefStrcut.h"

using namespace std;
class CKingBaseDb:public InterfaceDBClass
{
private:
	KCIConnection* conn;
	std::string logFilePath;
public: 
	CKingBaseDb();
	~CKingBaseDb();
public:
	
	bool InitDB(string host, int port, string user, string pwd, string dbname);

	bool TestDbConnect();

	bool KingBaseCloseDb();

	int KingBaseQueryMultipleSQL(const std::string& SQL, std::map<string, std::vector<std::map<string, string>>>& resData);

	bool ExecSQL(const string& sql);

	KCIResult* KingBaseExecSQL(const string& sql);

	KCIResult* KingBaseExecSqlBlobData(const string& sql, char* bolbData, int& blobSize);

	void KingBaseGetValues(KCIResult* res, std::vector<std::map<string, string>>& data);

	void KingBaseFreeResult(KCIResult* result);

	bool KB_CheckResHasData(KCIResult* res);

	std::string GetErrMsg();
private:
	
};

