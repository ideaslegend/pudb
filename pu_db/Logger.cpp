
#include "Logger.h"

Logger* global_logger = Logger::getInstance();

Logger* Logger::instance = nullptr;

Logger::Logger() :logPath("pu_db_log.log") 
{
    m_logLevel = LogLevel::INFO;
    m_logFile.open(logPath, std::ios::app);

    if (!m_logFile.is_open())
    {
        std::cerr << "Failed to open log file: " << logPath << std::endl;
    }
}

Logger::~Logger() 
{
    if (m_logFile.is_open()) 
    {
        m_logFile.close();
    }
}


Logger* Logger::getInstance() 
{
    static std::once_flag flag;

    std::call_once(flag, []() {
        instance = new Logger();
        });
    return instance;
}

// 设置日志文件路径
void Logger::setLogFile(const std::string& filePath) 
{
    logPath = filePath;

    std::lock_guard<std::mutex> lock(mutex_);
    m_logFile.open(logPath, std::ios::app);

    if (!m_logFile.is_open()) 
    {
        std::cerr << "Failed to open log file: " << logPath << std::endl;
    }

}

// 设置日志级别
void Logger::setLogLevel(LogLevel level) 
{
    std::lock_guard<std::mutex> lock(mutex_);
    m_logLevel = level;
}

// 记录日志
void Logger::log(LogLevel level, const std::string& message) 
{
    if (level < m_logLevel) 
    {
        return;
    }

    std::string timestamp = getCurrentTimestamp();
    std::string logMessage = formatMessage(level, timestamp, message);

    std::lock_guard<std::mutex> lock(mutex_);
    std::cout << logMessage << std::endl;

    // 输出到文件
    if (m_logFile.is_open()) 
    {
        m_logFile << logMessage << std::endl;
        m_logFile.flush();
    }
   
}


void Logger::debug(const std::string& message) 
{
    log(LogLevel::DEBUG, message);
}

void Logger::info(const std::string& message) 
{
    log(LogLevel::INFO, message);
}

void Logger::warning(const std::string& message) 
{
    log(LogLevel::WARNING, message);
}

void Logger::error(const std::string& message) 
{
    log(LogLevel::LOG_ERROR, message);
}

void Logger::critical(const std::string& message) 
{
    log(LogLevel::CRITICAL, message);
}


std::string Logger::getCurrentTimestamp() 
{
    auto now = std::chrono::system_clock::now();
    auto now_time = std::chrono::system_clock::to_time_t(now);
    auto now_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()) % 1000;

    std::stringstream ss;
    ss << std::put_time(std::localtime(&now_time), "%Y-%m-%d %H:%M:%S");
    ss << '.' << std::setfill('0') << std::setw(3) << now_ms.count();
    return ss.str();
}

std::string Logger::formatMessage(LogLevel level, const std::string& timestamp, const std::string& message) 
{
    std::string levelStr;
    switch (level) {
    case LogLevel::DEBUG:    levelStr = "DEBUG";    break;
    case LogLevel::INFO:     levelStr = "INFO";     break;
    case LogLevel::WARNING:  levelStr = "WARNING";  break;
    case LogLevel::LOG_ERROR:    levelStr = "ERROR";    break;
    case LogLevel::CRITICAL: levelStr = "CRITICAL"; break;
    default:                 levelStr = "UNKNOWN";  break;
    }

    return "[" + timestamp + "] [" + levelStr + "] " + message;
}