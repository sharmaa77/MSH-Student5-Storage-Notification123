#include "DeviceFailure.h"
#include "Logger.h"

#include <algorithm>

std::string FailureEvent::describe() const
{
    return deviceType + " '" + deviceName + "' failed: " + reason;
}

void FailureSubject::attachFailureObserver(DeviceFailureObserver* observer)
{
    if (observer == 0)
    {
        return;
    }
    if (std::find(observers_.begin(), observers_.end(), observer) == observers_.end())
    {
        observers_.push_back(observer);
    }
}

void FailureSubject::detachFailureObserver(DeviceFailureObserver* observer)
{
    observers_.erase(std::remove(observers_.begin(), observers_.end(), observer),
                     observers_.end());
}

std::size_t FailureSubject::failureObserverCount() const
{
    return observers_.size();
}

void FailureSubject::notifyFailure(const std::string& deviceName,
                                   const std::string& deviceType,
                                   const std::string& reason)
{
    FailureEvent event;
    event.deviceName = deviceName;
    event.deviceType = deviceType;
    event.reason = reason;
    event.time = Logger::timestamp();

    std::vector<DeviceFailureObserver*> copy = observers_;
    for (std::size_t i = 0; i < copy.size(); ++i)
    {
        copy[i]->onDeviceFailure(event);
    }
}
