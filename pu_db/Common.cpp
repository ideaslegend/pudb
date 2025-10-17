#include "Common.h"

#include <string>
#include <codecvt>
#include <locale>
using namespace std;

#include <vector>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#else
#include <iconv.h>
#include <errno.h>
#endif





string EncodingConverter::int_to_string(long long int number, int legenth)
{
	if (legenth == 0)
	{
		return "";
	}
	stringstream ss;
	ss << setw(legenth) << setfill('0') << number;
	string str;
	str = ss.str();
	return str;
}

#ifdef _WIN32

// Convert multibyte (specified codepage) -> UTF-16
std::wstring EncodingConverter::multibyte_to_wide(const char* data, int len, unsigned int codepage) {
	if (len == 0) 
		return std::wstring();

	int wlen = MultiByteToWideChar(codepage, MB_ERR_INVALID_CHARS, data, len, nullptr, 0);

	if (wlen <= 0) 
		throw std::runtime_error("MultiByteToWideChar size failed");

	std::wstring wide(static_cast<size_t>(wlen), L'\0');

	int rc = MultiByteToWideChar(codepage, MB_ERR_INVALID_CHARS, data, len, &wide[0], wlen);

	if (rc <= 0) 
		throw std::runtime_error("MultiByteToWideChar convert failed");

	return wide;
}

// Convert UTF-16 -> multibyte (specified codepage)
std::string EncodingConverter::wide_to_multibyte(const wchar_t* data, int len, unsigned int codepage) {
	if (len == 0) 
		return std::string();
	try
	{
		int blen = WideCharToMultiByte(codepage, 0, data, len, nullptr, 0, nullptr, nullptr);

		if (blen <= 0)
			throw std::runtime_error("WideCharToMultiByte size failed");

		std::string bytes(static_cast<size_t>(blen), '\0');

		int rc = WideCharToMultiByte(codepage, 0, data, len, &bytes[0], blen, nullptr, nullptr);
		if (rc <= 0)
			throw std::runtime_error("WideCharToMultiByte convert failed");

		return bytes;
	}
	catch (const std::exception& erro)
	{
		global_logger->error(erro.what());
	}
	return "";
}

std::string EncodingConverter::gbk_to_utf8(const std::string& gbk) {
	// 936 = CP936 (GBK); use explicit codepage to avoid depending on system ACP
	std::wstring wide = multibyte_to_wide(gbk.data(), static_cast<int>(gbk.size()), 936);
	return wide_to_multibyte(wide.data(), static_cast<int>(wide.size()), CP_UTF8);
}

std::string EncodingConverter::utf8_to_gbk(const std::string& utf8) {
	std::wstring wide = multibyte_to_wide(utf8.data(), static_cast<int>(utf8.size()), CP_UTF8);
	return wide_to_multibyte(wide.data(), static_cast<int>(wide.size()), 936);
}

#else // POSIX (Linux/macOS)

static std::string convert_iconv_with_alias(const std::string& input,
	const char* from_cs, const char* to_cs) {
	// Try primary charset; if fails and GBK is involved, try CP936 alias
	auto try_convert = [&](const char* from_try, const char* to_try) -> std::string {
		iconv_t cd = iconv_open(to_try, from_try);
		if (cd == (iconv_t)-1) return std::string(); // signal failure

		size_t inleft = input.size();
		const char* pin = input.data();

		// UTF-8 worst-case expansion: <=4x; give headroom
		size_t outcap = inleft * 4 + 64;
		std::vector<char> out(outcap);
		char* pout = out.data();
		size_t outleft = out.size();

		while (inleft > 0) {
			size_t res = iconv(cd,
				const_cast<char**>(&pin), &inleft,
				&pout, &outleft);
			if (res != (size_t)-1) break;

			if (errno == E2BIG) {
				// grow buffer and continue
				size_t used = out.size() - outleft;
				out.resize(out.size() * 2 + 64);
				pout = out.data() + used;
				outleft = out.size() - used;
				continue;
			}
			iconv_close(cd);
			if (errno == EILSEQ) throw std::runtime_error("Invalid multibyte sequence");
			if (errno == EINVAL) throw std::runtime_error("Incomplete multibyte sequence");
			throw std::runtime_error("iconv conversion failed");
		}

		iconv_close(cd);
		size_t used = out.size() - outleft;
		return std::string(out.data(), used);
		};

	// 1) primary attempt
	std::string out = try_convert(from_cs, to_cs);
	if (!out.empty() || input.empty()) return out;

	// 2) alias fallback for GBK <-> CP936
	const bool from_is_gbk = std::string(from_cs) == "GBK";
	const bool to_is_gbk = std::string(to_cs) == "GBK";
	if (from_is_gbk) {
		out = try_convert("CP936", to_cs);
		if (!out.empty()) return out;
	}
	if (to_is_gbk) {
		out = try_convert(from_cs, "CP936");
		if (!out.empty()) return out;
	}

	throw std::runtime_error("iconv_open failed for requested charsets");
}

std::string EncodingConverter::gbk_to_utf8(const std::string& gbk) {
	return convert_iconv_with_alias(gbk, "GBK", "UTF-8");
}

std::string EncodingConverter::utf8_to_gbk(const std::string& utf8) {
	return convert_iconv_with_alias(utf8, "UTF-8", "GBK");
}

#endif



#include <sstream>
#include <algorithm>
#include <cctype>

std::vector<std::string> StringUtils::split(const std::string& str, char delimiter, bool skipEmpty) {
	std::vector<std::string> result;
	std::stringstream ss(str);
	std::string token;

	while (std::getline(ss, token, delimiter)) {
		if (!skipEmpty || !token.empty()) {
			result.push_back(token);
		}
	}

	return result;
}

std::vector<std::string> StringUtils::split(const std::string& str, const std::string& delimiter, bool skipEmpty) {
	std::vector<std::string> result;

	if (str.empty() || delimiter.empty()) {
		if (!skipEmpty || !str.empty()) {
			result.push_back(str);
		}
		return result;
	}

	size_t start = 0;
	size_t end = 0;

	while ((end = str.find(delimiter, start)) != std::string::npos) {
		std::string token = str.substr(start, end - start);
		if (!skipEmpty || !token.empty()) {
			result.push_back(token);
		}
		start = end + delimiter.length();
	}

	// 添加最后一个部分
	std::string lastToken = str.substr(start);
	if (!skipEmpty || !lastToken.empty()) {
		result.push_back(lastToken);
	}

	return result;
}

std::string StringUtils::trim(const std::string& str) {
	// 查找第一个非空白字符
	auto start = std::find_if(str.begin(), str.end(), [](unsigned char ch) {
		return !std::isspace(ch);
		});

	// 查找最后一个非空白字符
	auto end = std::find_if(str.rbegin(), str.rend(), [](unsigned char ch) {
		return !std::isspace(ch);
		}).base();

	// 如果字符串全是空白字符
	if (start >= end) {
		return "";
	}

	return std::string(start, end);
}

std::vector<std::string> StringUtils::splitAndTrim(const std::string& str, char delimiter, bool skipEmpty) {
	std::vector<std::string> tokens = split(str, delimiter, false);
	std::vector<std::string> result;

	for (const auto& token : tokens) {
		std::string trimmed = trim(token);
		if (!skipEmpty || !trimmed.empty()) {
			result.push_back(trimmed);
		}
	}

	return result;
}

std::vector<std::string> StringUtils::splitSqlStatements(const std::string& sqlText, bool skipEmpty) {
	std::vector<std::string> statements;
	std::string currentStatement = "";

	bool inSingleQuote = false;      // 是否在单引号字符串中
	bool inDoubleQuote = false;      // 是否在双引号字符串中
	bool inBacktick = false;         // 是否在反引号标识符中
	bool inSingleLineComment = false; // 是否在单行注释中
	bool inMultiLineComment = false;  // 是否在多行注释中

	for (size_t i = 0; i < sqlText.length(); ++i) {
		char ch = sqlText[i];
		char nextCh = (i + 1 < sqlText.length()) ? sqlText[i + 1] : '\0';

		// 处理换行符 - 结束单行注释
		if (ch == '\n' || ch == '\r') {
			if (inSingleLineComment) {
				inSingleLineComment = false;
				currentStatement += ' '; // 用空格替换换行
				continue;
			}
		}

		// 如果在注释中，跳过内容
		if (inSingleLineComment || inMultiLineComment) {
			// 检查多行注释结束
			if (inMultiLineComment && ch == '*' && nextCh == '/') {
				inMultiLineComment = false;
				++i; // 跳过 '/'
			}
			continue;
		}

		// 检查注释开始
		if (ch == '-' && nextCh == '-' && !inSingleQuote && !inDoubleQuote && !inBacktick) {
			inSingleLineComment = true;
			continue;
		}

		if (ch == '/' && nextCh == '*' && !inSingleQuote && !inDoubleQuote && !inBacktick) {
			inMultiLineComment = true;
			++i; // 跳过 '*'
			continue;
		}

		// 处理字符串和标识符的引号
		if (!inSingleLineComment && !inMultiLineComment) {
			if (ch == '\'' && !inDoubleQuote && !inBacktick) {
				inSingleQuote = !inSingleQuote;
			}
			else if (ch == '"' && !inSingleQuote && !inBacktick) {
				inDoubleQuote = !inDoubleQuote;
			}
			else if (ch == '`' && !inSingleQuote && !inDoubleQuote) {
				inBacktick = !inBacktick;
			}
		}

		// 处理分号 - 语句结束标志
		if (ch == ';' && !inSingleQuote && !inDoubleQuote && !inBacktick) {
			// 清理并添加当前语句
			std::string cleanStatement = cleanSqlStatement(currentStatement);
			if (!skipEmpty || !cleanStatement.empty()) {
				statements.push_back(cleanStatement);
			}
			currentStatement = "";
		}
		else {
			currentStatement += ch;
		}
	}

	// 处理最后一个语句（可能没有分号结尾）
	if (!currentStatement.empty()) {
		std::string cleanStatement = cleanSqlStatement(currentStatement);
		if (!skipEmpty || !cleanStatement.empty()) {
			statements.push_back(cleanStatement);
		}
	}

	return statements;
}

std::string StringUtils::cleanSqlStatement(const std::string& sql) {
	std::string result = "";
	bool inSingleQuote = false;
	bool inDoubleQuote = false;
	bool inBacktick = false;
	bool inSingleLineComment = false;
	bool inMultiLineComment = false;
	bool lastCharWasSpace = false;

	for (size_t i = 0; i < sql.length(); ++i) {
		char ch = sql[i];
		char nextCh = (i + 1 < sql.length()) ? sql[i + 1] : '\0';

		// 处理换行符
		if (ch == '\n' || ch == '\r') {
			if (inSingleLineComment) {
				inSingleLineComment = false;
			}
			if (!inSingleQuote && !inDoubleQuote && !inBacktick && !result.empty()) {
				if (!lastCharWasSpace) {
					result += ' ';
					lastCharWasSpace = true;
				}
			}
			continue;
		}

		// 如果在注释中，跳过
		if (inSingleLineComment || inMultiLineComment) {
			if (inMultiLineComment && ch == '*' && nextCh == '/') {
				inMultiLineComment = false;
				++i;
			}
			continue;
		}

		// 检查注释开始
		if (ch == '-' && nextCh == '-' && !inSingleQuote && !inDoubleQuote && !inBacktick) {
			inSingleLineComment = true;
			continue;
		}

		if (ch == '/' && nextCh == '*' && !inSingleQuote && !inDoubleQuote && !inBacktick) {
			inMultiLineComment = true;
			++i;
			continue;
		}

		// 处理引号
		if (ch == '\'' && !inDoubleQuote && !inBacktick) {
			inSingleQuote = !inSingleQuote;
		}
		else if (ch == '"' && !inSingleQuote && !inBacktick) {
			inDoubleQuote = !inDoubleQuote;
		}
		else if (ch == '`' && !inSingleQuote && !inDoubleQuote) {
			inBacktick = !inBacktick;
		}

		// 处理空白字符
		if (std::isspace(ch) && !inSingleQuote && !inDoubleQuote && !inBacktick) {
			if (!lastCharWasSpace && !result.empty()) {
				result += ' ';
				lastCharWasSpace = true;
			}
		}
		else {
			result += ch;
			lastCharWasSpace = false;
		}
	}

	// 去除首尾空白
	return trim(result);
}
