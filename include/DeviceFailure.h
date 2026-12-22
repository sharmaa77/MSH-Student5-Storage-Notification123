#ifndef MSH_DEVICE_FAILURE_H
#define MSH_DEVICE_FAILURE_H

#include <cstddef>
#include <string>
#include <vector>

struct FailureEvent
{
    std::string deviceName;
    std::string deviceType;
    std::string reason;
    std::string time;

    std::string describe() const;
};

class DeviceFailureObserver
{
public:
    virtual ~DeviceFailureObserver() {}
    virtual void onDeviceFailure(const FailureEvent& event) = 0;
};

class FailureSubject
{
public:
    virtual ~FailureSubject() {}

    void attachFailureObserver(DeviceFailureObserver* observer);
    void detachFailureObserver(DeviceFailureObserver* observer);
    std::size_t failureObserverCount() const;

    void notifyFailure(const std::string& deviceName,
                       const std::string& deviceType,
                       const std::string& reason);

private:
    std::vector<DeviceFailureObserver*> observers_;
};

#endif
