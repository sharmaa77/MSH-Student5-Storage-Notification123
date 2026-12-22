#include "DeviceFailure.h"
#include "InfoScreens.h"
#include "Logger.h"
#include "NotificationManager.h"
#include "NotificationSettingsMenu.h"

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

class DemoDevice : public FailureSubject
{
public:
    DemoDevice(const std::string& name, const std::string& type)
        : name_(name), type_(type), active_(true) {}

    const std::string& name() const { return name_; }
    const std::string& type() const { return type_; }
    bool isActive() const { return active_; }

    void fail(const std::string& reason)
    {
        active_ = false;
        notifyFailure(name_, type_, reason);
    }

    void repair() { active_ = true; }

private:
    std::string name_;
    std::string type_;
    bool active_;
};

static void showMenu()
{
    std::cout << std::endl
              << "MY SWEET HOME (MSH) - Student 5 module demo" << std::endl
              << "[1] Simulate a device failure" << std::endl
              << "[2] Notification options (Log / Alarm / SMS)" << std::endl
              << "[8] Manual" << std::endl
              << "[9] About" << std::endl
              << "[10] Shutdown" << std::endl
              << "Your choice: ";
}

int main()
{
    Logger& logger = Logger::instance();
    if (!logger.open("msh_operations.log"))
    {
        std::cerr << "Cannot create the log file msh_operations.log" << std::endl;
        return 1;
    }
    logger.log("SYSTEM", "MSH started");

    NotificationManager notifications(std::cout);

    std::vector<DemoDevice*> devices;
    devices.push_back(new DemoDevice("Philips Hue", "Light"));
    devices.push_back(new DemoDevice("Sony A7", "Camera"));
    devices.push_back(new DemoDevice("Samsung QLED", "TV"));
    for (std::size_t i = 0; i < devices.size(); ++i)
    {
        devices[i]->attachFailureObserver(&notifications);
    }

    About about;
    about.setGroupName("(group name)");
    about.addDeveloper("220201955", "Sharmarke Abdi Ahmed", "Storage and Notification Developer");

    Manual manual;
    NotificationSettingsMenu settings(notifications, std::cin, std::cout);

    std::string line;
    bool running = true;
    while (running)
    {
        showMenu();
        if (!std::getline(std::cin, line))
        {
            break;
        }
        int choice = std::atoi(line.c_str());
        switch (choice)
        {
        case 1:
        {
            std::cout << "Which device fails?" << std::endl;
            for (std::size_t i = 0; i < devices.size(); ++i)
            {
                std::cout << "  [" << (i + 1) << "] " << devices[i]->type() << " "
                          << devices[i]->name()
                          << (devices[i]->isActive() ? "" : " (already failed)") << std::endl;
            }
            std::cout << "Device number: ";
            std::getline(std::cin, line);
            int number = std::atoi(line.c_str());
            if (number >= 1 && number <= static_cast<int>(devices.size()))
            {
                logger.logMenu(1, "Simulate failure of " + devices[number - 1]->name());
                devices[number - 1]->fail("No response from the device");
                devices[number - 1]->repair();
            }
            else
            {
                std::cout << "Invalid device number." << std::endl;
            }
            break;
        }
        case 2:
            settings.run();
            break;
        case 8:
            manual.display(std::cout);
            break;
        case 9:
            about.display(std::cout);
            break;
        case 10:
            logger.logMenu(10, "Shutdown");
            running = false;
            break;
        default:
            std::cout << "Unknown menu item. Please type 1, 2, 8, 9 or 10." << std::endl;
            logger.log("MENU", "Unknown input: " + line);
            break;
        }
    }

    for (std::size_t i = 0; i < devices.size(); ++i)
    {
        delete devices[i];
    }

    logger.log("SYSTEM", "MSH shut down");
    logger.close();
    std::cout << "MSH is shut down. The operation log is saved in msh_operations.log" << std::endl;
    return 0;
}
