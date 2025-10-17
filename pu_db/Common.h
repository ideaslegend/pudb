#pragma once
#include "DefStrcut.h"
#include <vector>
#include <string>	



#include <stdexcept>

class EncodingConverter {
public:
	// GBK bytes -> UTF-8 bytes (std::string holds UTF-8)
	static std::string gbk_to_utf8(const std::string& gbk);

	// UTF-8 bytes -> GBK bytes
	static std::string utf8_to_gbk(const std::string& utf8);

private:
#ifdef _WIN32
	// Helpers for Windows wide-char roundtrip
	static std::wstring multibyte_to_wide(const char* data, int len, unsigned int codepage);
	static std::string wide_to_multibyte(const wchar_t* data, int len, unsigned int codepage);
#endif
public:
	static std::string int_to_string(long long int number, int legenth);
};


/**
 * 字符串工具类
 */
class StringUtils {
public:
    /**
     * 根据指定字符分割字符串
     * @param str 要分割的字符串
     * @param delimiter 分隔符字符
     * @param skipEmpty 是否跳过空字符串，默认为false
     * @return 分割后的字符串vector
     */
    static std::vector<std::string> split(const std::string& str, char delimiter, bool skipEmpty = false);

    /**
     * 根据字符串分隔符分割字符串
     * @param str 要分割的字符串
     * @param delimiter 分隔符字符串
     * @param skipEmpty 是否跳过空字符串，默认为false
     * @return 分割后的字符串vector
     */
    static std::vector<std::string> split(const std::string& str, const std::string& delimiter, bool skipEmpty = false);

    /**
     * 去除字符串首尾空白字符
     * @param str 要处理的字符串
     * @return 去除空白后的字符串
     */
    static std::string trim(const std::string& str);

    /**
     * 根据指定字符分割字符串并去除每个子串的首尾空白
     * @param str 要分割的字符串
     * @param delimiter 分隔符字符
     * @param skipEmpty 是否跳过空字符串，默认为true
     * @return 分割并去除空白后的字符串vector
     */
    static std::vector<std::string> splitAndTrim(const std::string& str, char delimiter, bool skipEmpty = true);

    /**
     * 智能分割SQL语句
     * 正确处理字符串字面量、注释、多行语句等复杂情况
     * @param sqlText 包含多个SQL语句的文本
     * @param skipEmpty 是否跳过空语句，默认为true
     * @return 分割后的SQL语句vector
     */
    static std::vector<std::string> splitSqlStatements(const std::string& sqlText, bool skipEmpty = true);

    /**
     * 清理SQL语句
     * 去除注释、多余空白、空行等，保留有效的SQL内容
     * @param sql 原始SQL语句
     * @return 清理后的SQL语句
     */
    static std::string cleanSqlStatement(const std::string& sql);
};
