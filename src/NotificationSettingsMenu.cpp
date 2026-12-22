#include "NotificationSettingsMenu.h"
#include "Logger.h"

#include <cctype>
#include <string>

NotificationSettingsMenu::NotificationSettingsMenu(NotificationManager& manager,
                                                   std::istream& in, std::ostream& out)
    : manager_(manager), in_(in), out_(out)
{
}

void NotificationSettingsMenu::show() const
{
    out_ << std::endl
         << "--- NOTIFICATION OPTIONS (device failures) ---" << std::endl
         << "Current: " << manager_.optionsText() << std::endl
         << "[L] Log message on/off" << std::endl
         << "[A] Alarm on/off" << std::endl
         << "[S] SMS on/off" << std::endl
         << "[P] Set SMS phone number" << std::endl
         << "[B] Back to main menu" << std::endl
         << "Your choice: ";
}

void NotificationSettingsMenu::askPhoneNumber()
{
    out_ << "Enter phone number: ";
    std::string phone;
    if (std::getline(in_, phone) && !phone.empty())
    {
        manager_.setPhoneNumber(phone);
        out_ << "Phone number saved." << std::endl;
    }
    else
    {
        out_ << "Phone number not changed." << std::endl;
    }
}

void NotificationSettingsMenu::run()
{
    Logger::instance().log("MENU", "Notification options opened");
    std::string line;
    while (true)
    {
        show();
        if (!std::getline(in_, line))
        {
            break;
        }
        if (line.empty())
        {
            continue;
        }
        char choice = static_cast<char>(std::toupper(static_cast<unsigned char>(line[0])));

        if (choice == 'B')
        {
            break;
        }
        else if (choice == 'L' || choice == 'A' || choice == 'S')
        {
            manager_.toggle(choice);
            if (choice == 'S' && manager_.isEnabled('S') && manager_.phoneNumber().empty())
            {
                askPhoneNumber();
            }
            out_ << "Saved. " << manager_.optionsText() << std::endl;
        }
        else if (choice == 'P')
        {
            askPhoneNumber();
        }
        else
        {
            out_ << "Unknown option '" << line[0] << "'. Please press L, A, S, P or B." << std::endl;
        }
    }
    Logger::instance().log("MENU", "Notification options closed: " + manager_.optionsText());
}
