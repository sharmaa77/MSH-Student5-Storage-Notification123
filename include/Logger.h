#ifndef MSH_LOGGER_H
#define MSH_LOGGER_H

#include <fstream>
#include <string>

class Logger
{
public:
    static Logger& instance();

    bool open(const std::string& path);
    void close();
    bool isOpen() const;
    const std::string& path() const;

    void log(const std::string& category, const std::string& message);
    void logMenu(int menuItem, const std::string& detail);

    static std::string timestamp();

private:
    Logger();
    ~Logger();
    Logger(const Logger&);
    Logger& operator=(const Logger&);

    std::ofstream file_;
    std::string path_;
};

#endif
