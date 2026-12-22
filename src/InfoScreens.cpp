#include "InfoScreens.h"
#include "Logger.h"

void Manual::display(std::ostream& out) const
{
    Logger::instance().logMenu(8, "Manual displayed");
    out << std::endl
        << "=============== MY SWEET HOME (MSH) - USER MANUAL ===============" << std::endl
        << "Type the number of a menu item and press Enter. After every" << std::endl
        << "operation the main menu is shown again." << std::endl
        << std::endl
        << "[1] Get Home Status  - shows the current state, mode and all" << std::endl
        << "                       sensors and actuators." << std::endl
        << "[2] Add Device       - enter how many devices, then the letter:" << std::endl
        << "                       (L)ight, (D)etectors smoke & gas, (C)amera, (T)V." << std::endl
        << "                       Example: 2, then 3, then C adds three cameras." << std::endl
        << "                       New devices copy the configuration of the" << std::endl
        << "                       existing device of the same kind." << std::endl
        << "[3] Remove Device    - (L)ight, (D)etectors, (C)amera, (T)V." << std::endl
        << "[4] Power on Device  - (L)ight, (D)etectors, (C)amera, (T)V, (S)ound System." << std::endl
        << "[5] Power off Device - same letters. Detectors and the alarm are critical" << std::endl
        << "                       devices and can NOT be powered off." << std::endl
        << "[6] Change Mode      - (N)ormal: light on, TV off, music off" << std::endl
        << "                       (E)vening: light off, TV off, music off" << std::endl
        << "                       (P)arty: light on, TV off, music on" << std::endl
        << "                       (C)inema: light off, TV on, music off" << std::endl
        << "                       Camera and detectors stay on in every mode." << std::endl
        << "[7] Change State     - (N)ormal, (H)igh Performance, (L)ow Power, (S)leep," << std::endl
        << "                       (P)revious one. Earlier states are kept in a list." << std::endl
        << "[8] Manual           - shows this text." << std::endl
        << "[9] About            - product and developer information." << std::endl
        << "[10] Shutdown        - closes the operation log and stops the MSH." << std::endl
        << std::endl
        << "SECURITY AND DETECTION" << std::endl
        << "- Motion seen by the camera while security is active: alarm, lights on," << std::endl
        << "  then a call to the police, one after the other." << std::endl
        << "- Smoke or gas detected: the alarm starts. If you do not stop it, the" << std::endl
        << "  lights blink every second; if you still do not answer, the fire" << std::endl
        << "  station is called. You can interrupt this sequence." << std::endl
        << std::endl
        << "DEVICE FAILURES AND NOTIFICATIONS" << std::endl
        << "- If a device fails, you are informed by the channels you chose:" << std::endl
        << "  (L)og message, (A)larm and/or (S)MS. Open the notification options" << std::endl
        << "  to switch each one on or off and to enter the SMS phone number." << std::endl
        << std::endl
        << "OPERATION LOG" << std::endl
        << "- Every operation is saved with date and time in the log file" << std::endl
        << "  (msh_operations.log). The file is created when the MSH starts and" << std::endl
        << "  closed at shutdown." << std::endl
        << "==================================================================" << std::endl;
}

About::About()
    : productName_("My Sweet Home (MSH)"),
      version_("1.0"),
      course_("CENG-464 Design Patterns with C++ - Term Project 2026"),
      groupName_("")
{
}

void About::addDeveloper(const std::string& studentNumber,
                         const std::string& name,
                         const std::string& role)
{
    Developer developer;
    developer.studentNumber = studentNumber;
    developer.name = name;
    developer.role = role;
    developers_.push_back(developer);
}

void About::setGroupName(const std::string& groupName)
{
    groupName_ = groupName;
}

void About::display(std::ostream& out) const
{
    Logger::instance().logMenu(9, "About displayed");
    out << std::endl
        << "========================= ABOUT =========================" << std::endl
        << "Product : " << productName_ << std::endl
        << "Version : " << version_ << std::endl
        << "Purpose : A smart home system with a screen panel that" << std::endl
        << "          manages the IoT devices of a home." << std::endl
        << "Course  : " << course_ << std::endl;
    if (!groupName_.empty())
    {
        out << "Group   : " << groupName_ << std::endl;
    }
    out << "Developers:" << std::endl;
    if (developers_.empty())
    {
        out << "  (no developers added)" << std::endl;
    }
    for (std::size_t i = 0; i < developers_.size(); ++i)
    {
        out << "  " << developers_[i].studentNumber << "  "
            << developers_[i].name << " - " << developers_[i].role << std::endl;
    }
    out << "=========================================================" << std::endl;
}
