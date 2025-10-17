#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include <mutex>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <ctime>


enum class LogLevel {
    DEBUG,
    INFO,
    WARNING,
    LOG_ERROR,
    CRITICAL
};

class Logger
{
private:
    static Logger* instance;

    std::ofstream m_logFile;
    LogLevel m_logLevel;
    std::mutex mutex_;
    std::string logPath;
private:
    // 析构函数
    Logger();
    ~Logger();

    std::string getCurrentTimestamp();
    // 格式化日志消息
    std::string formatMessage(LogLevel level, const std::string& timestamp, const std::string& message);
public:
	static Logger* getInstance();

	void setLogFile(const std::string& filePath);
    std::string getLogFilePath() {return logPath;}

	void setLogLevel(LogLevel level);

	void log(LogLevel level, const std::string& message);

    void debug(const std::string& message);

    void info(const std::string& message);

    void warning(const std::string& message);

    void error(const std::string& message);

    void critical(const std::string& message);

    // 禁止拷贝和赋值
    Logger(const Logger&) = delete;

    Logger& operator=(const Logger&) = delete;
};

