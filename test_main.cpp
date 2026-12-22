#include "DeviceFailure.h"
#include "InfoScreens.h"
#include "Logger.h"
#include "NotificationManager.h"
#include "NotificationSettingsMenu.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

static int failures = 0;
static int checks = 0;

static void check(bool condition, const std::string& what)
{
    ++checks;
    if (!condition)
    {
        ++failures;
        std::cout << "FAILED: " << what << std::endl;
    }
}

static bool contains(const std::string& text, const std::string& part)
{
    return text.find(part) != std::string::npos;
}

static std::string readFile(const std::string& path)
{
    std::ifstream in(path.c_str());
    std::ostringstream content;
    content << in.rdbuf();
    return content.str();
}

class TestDevice : public FailureSubject
{
public:
    void fail() { notifyFailure("Test Cam", "Camera", "Broken lens"); }
};

int main()
{
    const std::string logPath = "test_operations.log";
    Logger& logger = Logger::instance();

    check(logger.open(logPath), "log file can be created");
    check(logger.isOpen(), "log is open after open()");
    check(&logger == &Logger::instance(), "Logger is a singleton");

    std::ostringstream screen;
    NotificationManager manager(screen);
    check(manager.isEnabled('L'), "log message is on by default");
    check(!manager.isEnabled('A'), "alarm is off by default");
    check(!manager.isEnabled('S'), "SMS is off by default");
    check(!manager.setEnabled('X', true), "unknown key is rejected");

    TestDevice device;
    device.attachFailureObserver(&manager);
    device.attachFailureObserver(&manager);
    check(device.failureObserverCount() == 1, "observer attached only once");
    device.fail();
    check(manager.failuresReceived() == 1, "manager received the failure");
    check(contains(screen.str(), "[LOG"), "log message shown on screen");
    check(!contains(screen.str(), "SMS"), "no SMS when SMS is off");

    screen.str("");
    manager.setEnabled('a', true);
    manager.setEnabled('S', true);
    manager.setPhoneNumber("+90 555 000 00 00");
    device.fail();
    check(contains(screen.str(), "ALARM"), "alarm shown");
    check(contains(screen.str(), "A SMS is sent to +90 555 000 00 00"), "SMS shown with phone");

    screen.str("");
    manager.setEnabled('L', false);
    manager.setEnabled('A', false);
    manager.setEnabled('S', false);
    device.fail();
    check(screen.str().empty(), "nothing shown when all options are off");

    device.detachFailureObserver(&manager);
    device.fail();
    check(manager.failuresReceived() == 3, "detached observer is not called");

    std::istringstream keys("S\nP\n0555\nA\nx\nB\n");
    std::ostringstream menuOut;
    NotificationSettingsMenu menu(manager, keys, menuOut);
    menu.run();
    check(manager.isEnabled('S') && manager.isEnabled('A'), "menu switched SMS and alarm on");
    check(manager.phoneNumber() == "0555", "menu stored the phone number");
    check(contains(menuOut.str(), "Unknown option"), "menu rejects unknown keys");

    std::ostringstream info;
    Manual().display(info);
    check(contains(info.str(), "[10] Shutdown"), "manual lists all menu items");
    About about;
    about.addDeveloper("220201955", "Sharmarke Abdi Ahmed", "Storage and Notification Developer");
    info.str("");
    about.display(info);
    check(contains(info.str(), "220201955"), "about shows the developers");

    logger.close();
    check(!logger.isOpen(), "log is closed after close()");
    std::string log = readFile(logPath);
    check(contains(log, "operation log started"), "log has a start line");
    check(contains(log, "[FAILURE] Camera 'Test Cam' failed: Broken lens"), "failure logged");
    check(contains(log, "No notification sent"), "logged when all options are off");
    check(contains(log, "Menu [8] Manual displayed"), "menu operation logged");
    check(contains(log, "operation log closed"), "log has a closing line");

    std::cout << (checks - failures) << " of " << checks << " checks passed." << std::endl;
    return failures == 0 ? 0 : 1;
}
