#include "CDaMengDB.h"
#include "DefStrcut.h"
#include "Common.h"



CDaMengDB::CDaMengDB()
{
	this->SetDbCurrentType(DB_TYPE::TYPE_DAMENG_DB);
	henv = nullptr; 
	hcon = nullptr; 
	//hstmt = nullptr;
}
CDaMengDB::~CDaMengDB()
{
	if (hcon)
	{
		dpi_free_con(hcon);
		hcon = nullptr;
	}
	if (henv)
	{
		dpi_free_env(henv);
		henv = nullptr;	
	}
	
}

std::string CDaMengDB::NumericToString(const dpi_numeric_struct& num)
{
	long  long int numerator = 0;
	string Res = "";

	unsigned int byteDenominator = 1;

	for (size_t valIdx = 0; valIdx < DPI_MAX_NUMERIC_LEN; ++valIdx)
	{
		numerator += num.val[valIdx] * byteDenominator;
		byteDenominator <<= 8UI64;
	}

	int Sign = num.sign;
	int legenth = num.precision;


	if (Sign == 0)
	{
		numerator = -numerator;
		Res = EncodingConverter::int_to_string(numerator, legenth + 1);
	}
	else
	{
		Res = EncodingConverter::int_to_string(numerator, legenth);
	}



	int sacale = num.scale;
	if (sacale > 0)
	{
		Res.insert(Res.length() - sacale, ".");
	}
	return Res;


	//long long int l_lValue = 0;
	//int l_iLastVal = 1, l_iCurrentVal = 0;
	//int l_iLsd = 0, l_iMsd = 0;

	//for (int i = 0; i < 16 != 0; i++)
	//{
	//	l_iCurrentVal = (int)num.val[i];

	//	//取余数
	//	l_iLsd = l_iCurrentVal % 16;
	//	//取商
	//	l_iMsd = l_iCurrentVal / 16;

	//	l_lValue += l_iLastVal * l_iLsd;

	//	l_iLastVal = l_iLastVal * 16;

	//	l_lValue += l_iLastVal * l_iMsd;

	//	l_iLastVal = l_iLastVal * 16;
	//}

	//long l_lDivisor = 1;
	//for (int i = 0; i < num.scale; i++)
	//{
	//	l_lDivisor = l_lDivisor * 10;
	//}

	//return std::to_string((long  double)(l_lValue / (double)l_lDivisor));
}


bool CDaMengDB::InitDB(string host, int port, string user, string pwd, string dbname)
{ 
	DPIRETURN res;
	
	res = dpi_alloc_env(&henv);
	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_ENV, henv);

		global_logger->info(strErroMsg);

		return false;
	}


	sdint4 out_value = -2;

	res = dpi_get_env_attr(henv, DSQL_ATTR_LOCAL_CODE,&out_value,0,0);

	/*sdint4* p_env_value = new sdint4(PG_UTF8);

	res = dpi_set_env_attr(henv, DSQL_ATTR_LOCAL_CODE, p_env_value, 0);*/

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_ENV, henv);

		global_logger->info(strErroMsg);
	}

	res = dpi_alloc_con(henv, &hcon);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_ENV, henv);

		global_logger->info(strErroMsg);

		return false;
	}

	std::string DM_SVR = host + ":" + std::to_string(port);
	
	res = dpi_login(hcon, (sdbyte*)DM_SVR.c_str(), (sdbyte*)user.c_str(), (sdbyte*)pwd.c_str());

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_DBC, hcon);

		global_logger->info(strErroMsg);

		return false;
	}

	sdint4 value = PG_UTF8;

	return true;

}

bool CDaMengDB::TestDbConnect()
{
	bool res = false;
	std::string strSql = "SELECT 1";
	std::vector<std::map<string, string>> resData;
	ExecSQL("SELECT 1", resData);
	if (resData.size() > 0)
	{
		res = true;
	}
	return res;
}

bool CDaMengDB::ExecSQL(const std::string& sql)
{
	bool bRet = true;
	DPIRETURN res;

	dhstmt hstmt;
	
	res = dpi_alloc_stmt(hcon, &hstmt);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_STMT, hstmt);

		global_logger->info(strErroMsg);

		bRet = false;

		return bRet;
	}

	string strGbk = EncodingConverter::utf8_to_gbk(sql);
	sdbyte* SQL = (sdbyte*)(strGbk.c_str());
	
	res = dpi_exec_direct(hstmt, SQL);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_STMT, hstmt);

		global_logger->info(strErroMsg);

		//std::cout << strErroMsg << endl;

		bRet = false;
	}

	if (hstmt)
	{
		dpi_free_stmt(hstmt);

		hstmt = nullptr;
	}
	return bRet;
}

DPIRETURN CDaMengDB::ExecSQL(const std::string& sql, std::vector<std::map<string, string>>& resData)
{
	DPIRETURN res;

	dhstmt hstmt;

	res = dpi_alloc_stmt(hcon, &hstmt);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_STMT, hstmt);

		global_logger->info(strErroMsg);

		return res;
	}

	string strGbk = EncodingConverter::utf8_to_gbk(sql);
	sdbyte* SQL = (sdbyte*)(strGbk.c_str());
	
	res = dpi_exec_direct(hstmt, SQL);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_STMT, hstmt);

		global_logger->info(strErroMsg);

		//std::cout << strErroMsg << endl;
	}

	sdint8 row_num = 0;

	res = dpi_row_count(hstmt, &row_num);
	
	resData = bind_and_get_dmdb_results(hstmt);

	if (hstmt)
	{
		dpi_free_stmt(hstmt);

		hstmt = nullptr;
	}

	return res; 

}

DPIRETURN CDaMengDB::ExecSQL(const std::string& sql, std::map<string, std::vector<std::map<string, string>>>& resData)
{
	DPIRETURN res;

	dhstmt hstmt;

	res = dpi_alloc_stmt(hcon, &hstmt);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_STMT, hstmt);

		global_logger->info(strErroMsg);

		return res;
	}

	string strGbk = EncodingConverter::utf8_to_gbk(sql);
	sdbyte* SQL = (sdbyte*)(strGbk.c_str());

	res = dpi_exec_direct(hstmt, SQL);

	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_STMT, hstmt);

		global_logger->info(strErroMsg);

		//std::cout << strErroMsg << endl;
	}

	sdint8 row_num = 0;

	res = dpi_row_count(hstmt, &row_num);

	resData = bind_and_get_all_dmdb_results(hstmt);

	if (hstmt)
	{
		dpi_free_stmt(hstmt);

		hstmt = nullptr;
	}

	return res;
}

std::map<string, std::vector<std::map<string, string>>> CDaMengDB::bind_and_get_all_dmdb_results(dhstmt hstmt)
{
	std::map<string, std::vector<std::map<string, string>>> resDataInf;
	int ResNumSet = 0;
	do
	{
		ResNumSet++;
		
		resDataInf["result " + std::to_string(ResNumSet)] = bind_and_get_dmdb_results(hstmt);
		
	} while (dpi_more_results(hstmt) == DSQL_SUCCESS);
	return resDataInf;
}

std::vector<std::map<string, string>> CDaMengDB::bind_and_get_dmdb_results(dhstmt hstmt) 
{
	std::vector<std::map<string, string>> ResData;

	sdint2 num_cols = 0;

	dpi_number_columns(hstmt, &num_cols);

	if (num_cols > 0)
	{
		std::vector<void*> buffersVec(num_cols);

		slength* indicators = new slength[num_cols];

		sdint2 i = 0;

		vector<COL_INFO> colNames;

		for (size_t i = 0; i < num_cols; i++)
		{
			buffersVec[i] = nullptr;
			COL_INFO objColInfo = get_desc_column(hstmt, i + 1);

			colNames.push_back(objColInfo);

			if (!buffersVec[i])
			{

				if (objColInfo.col_type == DSQL_DEC)
				{

					buffersVec[i] = new dpi_numeric_t;
					dpi_bind_col(hstmt, i + 1, DSQL_C_NUMERIC, buffersVec[i], objColInfo.col_size, &indicators[i]);
				}
				else
				{
					buffersVec[i] = new char[objColInfo.col_size];

					memset(buffersVec[i], 0, objColInfo.col_size);

					dpi_bind_col(hstmt, i + 1, DSQL_C_CHAR, buffersVec[i], objColInfo.col_size, &indicators[i]);
				}

			}
		}

		ulength row_num;
		DPIRETURN rt = DSQL_ERROR;
		for (rt = dpi_fetch(hstmt, &row_num); DSQL_SUCCEEDED(rt) && rt != DSQL_NO_DATA; rt = dpi_fetch(hstmt, &row_num))
		{
			std::map<string, string> rowData;
			for (i = 0; i < num_cols; ++i)
			{
				//std::cout << colNames[i].col_name << ": " << std::string(buffers[i], indicators[i]) << " | ";
				if (indicators[i] == DSQL_NULL_DATA)
				{
					rowData[colNames[i].col_name] = "";
					continue;
				}

				if (colNames[i].col_type == DSQL_DEC)
				{
					dpi_numeric_t* num = (dpi_numeric_t*)buffersVec[i];

					string  str = NumericToString(*num);

					rowData[colNames[i].col_name] = str;
				}
				else
				{
					char* content = reinterpret_cast<char*>(buffersVec[i]);

					string  clo_data = std::string(content, indicators[i]);

					string utf_data = EncodingConverter::gbk_to_utf8(clo_data);

					rowData[colNames[i].col_name] = utf_data;
				}

			}
			ResData.push_back(rowData);

			if (ResData.size() > 10000)
			{
				break;
			}
			//std::cout << std::endl;
		}

		for (i = 0; i < num_cols; ++i)
		{
			delete[] buffersVec[i];
		}

		delete[] indicators;
	}

	return ResData;

}





//std::vector<std::map<string, string>> CDaMengDB::bind_and_get_dmdb_results(dhstmt hstmt)
//{
//	std::vector<std::map<string, string>> ResData;
//
//	sdint2 num_cols = 0;
//
//	dpi_number_columns(hstmt, &num_cols);
//
//	if (num_cols > 0)
//	{
//		char** buffers = new char* [num_cols];
//
//		slength* indicators = new slength[num_cols];
//
//		sdint2 i = 0;
//
//		vector<COL_INFO> colNames;
//
//		for (i = 0; i < num_cols; ++i) {
//			buffers[i] = nullptr;
//
//			COL_INFO objColInfo = get_desc_column(hstmt, i + 1);
//
//			colNames.push_back(objColInfo);
//
//			if (!buffers[i])
//			{
//
//				buffers[i] = new char[objColInfo.col_size + 1];
//
//				memset(buffers[i], 0, objColInfo.col_size + 1);
//
//				dpi_bind_col(hstmt, i + 1, DSQL_C_NCHAR, buffers[i], objColInfo.col_size, &indicators[i]);
//
//			}
//		}
//
//		ulength row_num;
//		DPIRETURN rt = DSQL_ERROR;
//		for (rt = dpi_fetch(hstmt, &row_num); DSQL_SUCCEEDED(rt) && rt != DSQL_NO_DATA; rt = dpi_fetch(hstmt, &row_num))
//		{
//			std::map<string, string> rowData;
//			for (i = 0; i < num_cols; ++i)
//			{
//				//std::cout << colNames[i].col_name << ": " << std::string(buffers[i], indicators[i]) << " | ";
//
//				if (indicators[i] == DSQL_NULL_DATA)
//				{
//					rowData[colNames[i].col_name] = "";
//					continue;
//				}
//				printf("col_name: %s, indicators: %d\n", buffers[i], indicators[i]);
//				
//				char* content = reinterpret_cast<char*>(buffers[i]);
//
//				string  clo_data = std::string(content, indicators[i]);
//
//				//string utf_data = EncodingConverter::gbk_to_utf8(clo_data);
//
//				//rowData[colNames[i].col_name] = utf_data;
//			}
//			ResData.push_back(rowData);
//
//			if (ResData.size() > 10000)
//			{
//				break;
//			}
//			//std::cout << std::endl;
//		}
//
//		for (i = 0; i < num_cols; ++i)
//		{
//			delete[] buffers[i];
//		}
//
//		delete[] buffers;
//		delete[] indicators;
//	}
//
//	return ResData;
//}

COL_INFO CDaMengDB::get_desc_column(dhstmt hstmt, sdint2 iCol)
{
	COL_INFO col_info;

	sdint2 col_Legnth = 0;
	sdint2 sql_type = 0;
	ulength col_sz = 0;
	sdint2 dec_digits = 0;
	sdint2 nullable = 0;

	dpi_desc_column(hstmt, iCol, nullptr, 0, &col_Legnth, &sql_type, &col_sz, &dec_digits, &nullable);

	sdint2 buf_length = col_Legnth + 1;

	sdbyte* col_name = new sdbyte[col_Legnth + 1];

	memset(col_name, 0, buf_length);

	dpi_desc_column(hstmt, iCol, col_name, buf_length,&col_Legnth, &sql_type,&col_sz,&dec_digits, &nullable);

	col_name[col_Legnth] = (sdbyte)'\0';

	std::string strRes(reinterpret_cast<char*>(col_name));

	col_info.col_name = strRes;
	col_info.col_type = sql_type;
	col_info.col_size = col_sz;
	col_info.dec_digits = dec_digits;
	col_info.nullable = nullable;

	delete[] col_name;

	return col_info;

}

std::string CDaMengDB::get_column_attribute(dhstmt hstmt, sdint2 iCol, sdint2 fld_id)
{
	dpointer chr_attr = nullptr;
	sdint2 chr_attr_len = 0;
	slength num_attr = 0;

	dpi_col_attr(hstmt, iCol, fld_id,nullptr,0, &chr_attr_len, &num_attr);

	sdint2 buf_length = chr_attr_len + 1;

	chr_attr = new  char[chr_attr_len + 1];

	memset(chr_attr, 0, buf_length);

	if (!dpi_col_attr(hstmt, iCol, fld_id, chr_attr, buf_length, &chr_attr_len, &num_attr))
	{
		return "";
	}

	std::string strRes(reinterpret_cast<char*>(chr_attr));

	delete[] chr_attr;

	return strRes;

}
void CDaMengDB::CloseDB()
{
	DPIRETURN res = dpi_logout(hcon);
	if (!DSQL_SUCCEEDED(res))
	{
		std::string strErroMsg = GetErrMsg(DSQL_HANDLE_ENV, hcon);

		global_logger->info(strErroMsg);
	}
	if (hcon)
	{
		dpi_free_con(hcon);
		hcon = nullptr;
	}
	if (henv)
	{
		dpi_free_env(henv);
		henv = nullptr;
	}
	
}

std::string CDaMengDB::GetErrMsg(sdint2 hndl_type, dhandle hndl)
{
	sdint4 err_code;

	sdint2 msg_len;

	sdbyte* err_msg = nullptr;

	//dpi_get_diag_rec(hndl_type, hndl, 1, &err_code, nullptr, 0, &msg_len);

	err_msg = new sdbyte[127]; 

	dpi_get_diag_rec(hndl_type, hndl, 1, &err_code, err_msg, 127, &msg_len);

	err_msg[msg_len] = '\0'; 

	//printf("err_msg = %s, err_code = %d\n", err_msg, err_code);

    std::string strRes(reinterpret_cast<char*>(err_msg));
	
	strRes += "  Error Code: ";

	strRes += std::to_string(err_code);

	strRes = EncodingConverter::gbk_to_utf8(strRes);

	delete[] err_msg;

	return strRes;
}


