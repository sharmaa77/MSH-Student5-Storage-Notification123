#include "Logger.h"

#include <ctime>
#include <sstream>

Logger& Logger::instance()
{
    static Logger theLogger;
    return theLogger;
}

Logger::Logger()
{
}

Logger::~Logger()
{
    close();
}

bool Logger::open(const std::string& path)
{
    if (file_.is_open())
    {
        close();
    }
    file_.open(path.c_str(), std::ios::out | std::ios::trunc);
    if (!file_.is_open())
    {
        return false;
    }
    path_ = path;
    file_ << "=== MSH operation log started at " << timestamp() << " ===" << std::endl;
    return true;
}

void Logger::close()
{
    if (file_.is_open())
    {
        file_ << "=== MSH operation log closed at " << timestamp() << " ===" << std::endl;
        file_.close();
    }
}

bool Logger::isOpen() const
{
    return file_.is_open();
}

const std::string& Logger::path() const
{
    return path_;
}

void Logger::log(const std::string& category, const std::string& message)
{
    if (!file_.is_open())
    {
        return;
    }
    file_ << "[" << timestamp() << "] [" << category << "] " << message << std::endl;
}

void Logger::logMenu(int menuItem, const std::string& detail)
{
    std::ostringstream text;
    text << "Menu [" << menuItem << "] " << detail;
    log("MENU", text.str());
}

std::string Logger::timestamp()
{
    std::time_t now = std::time(0);
    char buffer[32];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buffer);
}
