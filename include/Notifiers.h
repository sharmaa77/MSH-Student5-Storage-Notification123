#ifndef MSH_NOTIFIERS_H
#define MSH_NOTIFIERS_H

#include "DeviceFailure.h"

#include <ostream>
#include <string>

class Notifier
{
public:
    explicit Notifier(std::ostream& out) : out_(out) {}
    virtual ~Notifier() {}

    virtual void notify(const FailureEvent& event) = 0;
    virtual std::string name() const = 0;
    virtual char key() const = 0;

protected:
    std::ostream& out_;
};

class LogNotifier : public Notifier
{
public:
    explicit LogNotifier(std::ostream& out) : Notifier(out) {}
    virtual void notify(const FailureEvent& event);
    virtual std::string name() const { return "Log message"; }
    virtual char key() const { return 'L'; }
};

class AlarmNotifier : public Notifier
{
public:
    explicit AlarmNotifier(std::ostream& out) : Notifier(out) {}
    virtual void notify(const FailureEvent& event);
    virtual std::string name() const { return "Alarm"; }
    virtual char key() const { return 'A'; }
};

class SmsNotifier : public Notifier
{
public:
    explicit SmsNotifier(std::ostream& out) : Notifier(out) {}
    virtual void notify(const FailureEvent& event);
    virtual std::string name() const { return "SMS"; }
    virtual char key() const { return 'S'; }

    void setPhoneNumber(const std::string& phone) { phone_ = phone; }
    const std::string& phoneNumber() const { return phone_; }

private:
    std::string phone_;
};

class NotifierFactory
{
public:
    static Notifier* create(char key, std::ostream& out);
};

#endif
