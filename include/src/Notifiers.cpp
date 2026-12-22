#include "Notifiers.h"
#include "Logger.h"

#include <cctype>

void LogNotifier::notify(const FailureEvent& event)
{
    out_ << "[LOG " << event.time << "] " << event.describe() << std::endl;
    Logger::instance().log("NOTIFY", "Log message shown: " + event.describe());
}

void AlarmNotifier::notify(const FailureEvent& event)
{
    out_ << "*** ALARM! *** The alarm is ringing: " << event.describe() << std::endl;
    Logger::instance().log("NOTIFY", "Alarm activated: " + event.describe());
}

void SmsNotifier::notify(const FailureEvent& event)
{
    std::string to = phone_.empty() ? std::string("the home owner") : phone_;
    out_ << "A SMS is sent to " << to << ": \"MSH: " << event.describe() << "\"" << std::endl;
    Logger::instance().log("NOTIFY", "SMS sent to " + to + ": " + event.describe());
}

Notifier* NotifierFactory::create(char key, std::ostream& out)
{
    switch (std::toupper(static_cast<unsigned char>(key)))
    {
    case 'L': return new LogNotifier(out);
    case 'A': return new AlarmNotifier(out);
    case 'S': return new SmsNotifier(out);
    default:  return 0;
    }
}
