#include "NotificationManager.h"
#include "Logger.h"

#include <cctype>
#include <sstream>

NotificationManager::NotificationManager(std::ostream& out)
    : out_(out), sms_(0), failuresReceived_(0)
{
    const char keys[] = { 'L', 'A', 'S' };
    for (int i = 0; i < 3; ++i)
    {
        Notifier* notifier = NotifierFactory::create(keys[i], out_);
        notifiers_.push_back(notifier);
        enabled_.push_back(keys[i] == 'L');
    }
    sms_ = static_cast<SmsNotifier*>(notifiers_[indexOf('S')]);
}

NotificationManager::~NotificationManager()
{
    for (std::size_t i = 0; i < notifiers_.size(); ++i)
    {
        delete notifiers_[i];
    }
}

void NotificationManager::onDeviceFailure(const FailureEvent& event)
{
    ++failuresReceived_;

    Logger::instance().log("FAILURE", event.describe());

    bool anyChannel = false;
    for (std::size_t i = 0; i < notifiers_.size(); ++i)
    {
        if (enabled_[i])
        {
            notifiers_[i]->notify(event);
            anyChannel = true;
        }
    }
    if (!anyChannel)
    {
        Logger::instance().log("NOTIFY", "No notification sent (all options are off)");
    }
}

int NotificationManager::indexOf(char key) const
{
    char upper = static_cast<char>(std::toupper(static_cast<unsigned char>(key)));
    for (std::size_t i = 0; i < notifiers_.size(); ++i)
    {
        if (notifiers_[i]->key() == upper)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool NotificationManager::setEnabled(char key, bool enabled)
{
    int index = indexOf(key);
    if (index < 0)
    {
        return false;
    }
    enabled_[index] = enabled;
    Logger::instance().log("SETTINGS", notifiers_[index]->name()
                           + (enabled ? " notification ON" : " notification OFF"));
    return true;
}

bool NotificationManager::isEnabled(char key) const
{
    int index = indexOf(key);
    return index >= 0 && enabled_[index];
}

bool NotificationManager::toggle(char key)
{
    return setEnabled(key, !isEnabled(key));
}

void NotificationManager::setPhoneNumber(const std::string& phone)
{
    sms_->setPhoneNumber(phone);
    Logger::instance().log("SETTINGS", "SMS phone number set to " + phone);
}

const std::string& NotificationManager::phoneNumber() const
{
    return sms_->phoneNumber();
}

std::string NotificationManager::optionsText() const
{
    std::ostringstream text;
    for (std::size_t i = 0; i < notifiers_.size(); ++i)
    {
        text << "(" << notifiers_[i]->key() << ")" << notifiers_[i]->name()
             << (enabled_[i] ? " [ON]  " : " [OFF]  ");
    }
    text << "Phone: " << (phoneNumber().empty() ? std::string("none") : phoneNumber());
    return text.str();
}
