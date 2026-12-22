#ifndef MSH_LOGGER_H
#define MSH_LOGGER_H

#include <fstream>
#include <string>

namespace msh {

/**
 * Operation log on persistent memory (REQ4) - Singleton pattern.
 * The file is created when the MSH starts and closed when it shuts down.
 * Any module may call Logger::instance().log(...).
 */
class Logger {
public:
    static Logger& instance();

    bool open(const std::string& path);
    void close();
    bool isOpen() const;
    const std::string& path() const;

    void log(const std::string& category, const std::string& message);

private:
    Logger();
    ~Logger();
    Logger(const Logger&);
    Logger& operator=(const Logger&);

    std::ofstream file_;
    std::string path_;
};

} // namespace msh

#endif
