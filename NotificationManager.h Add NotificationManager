#ifndef MSH_NOTIFICATION_MANAGER_H
#define MSH_NOTIFICATION_MANAGER_H

#include "DeviceFailure.h"
#include "Notifiers.h"

#include <ostream>
#include <string>
#include <vector>

class NotificationManager : public DeviceFailureObserver
{
public:
    explicit NotificationManager(std::ostream& out);
    virtual ~NotificationManager();

    virtual void onDeviceFailure(const FailureEvent& event);

    bool setEnabled(char key, bool enabled);
    bool isEnabled(char key) const;
    bool toggle(char key);

    void setPhoneNumber(const std::string& phone);
    const std::string& phoneNumber() const;

    std::string optionsText() const;

    std::size_t failuresReceived() const { return failuresReceived_; }

private:
    NotificationManager(const NotificationManager&);
    NotificationManager& operator=(const NotificationManager&);

    int indexOf(char key) const;

    std::ostream& out_;
    std::vector<Notifier*> notifiers_;
    std::vector<bool> enabled_;
    SmsNotifier* sms_;
    std::size_t failuresReceived_;
};

#endif
