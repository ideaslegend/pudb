#pragma once

#include "DPI.h"
#include "DPIext.h"
#include "DPItypes.h"

#include <string>
#include <map>	
#include <vector>
#include "DefStrcut.h"
using namespace std;

typedef struct columb_info
{
	//列名
	std::string col_name;
	//字段类型
	sdint2 col_type;
	//宽度
	ulength col_size;
	//小数位数
	sdint2 dec_digits;
	//是否允许为空 0：非空 1：允许空
	sdint2 nullable;

	columb_info() {
		col_name = "";
		col_type = 0;
		col_size = 0;
		dec_digits = 0;
		nullable = 1;	
	}

}COL_INFO,*P_COL_INFO;


class CDaMengDB:public InterfaceDBClass
{
private:
	dhenv henv; 

	dhcon hcon;
	
public:
	CDaMengDB();
	~CDaMengDB();
public:
	bool InitDB(std::string host, int port, std::string user, std::string pwd,string dbname);

	bool TestDbConnect();

	std::string GetErrMsg(sdint2 hndl_type, dhandle hndl);

	bool ExecSQL(const std::string& sql);

	DPIRETURN ExecSQL(const std::string& sql, std::vector<std::map<string, string>>& resData);

	DPIRETURN ExecSQL(const std::string& sql, std::map<string,std::vector<std::map<string, string>>>& resData);

	void CloseDB();

private:
	COL_INFO get_desc_column(dhstmt hstmt, sdint2 iCol);

	std::string get_column_attribute(dhstmt hstmt, sdint2 iCol, sdint2 fld_id);

	std::vector<std::map<string, string>> bind_and_get_dmdb_results(dhstmt hstmt);

	std::map<string,std::vector<std::map<string, string>>> bind_and_get_all_dmdb_results(dhstmt hstmt);

	std::string NumericToString(const dpi_numeric_struct& num);
};

