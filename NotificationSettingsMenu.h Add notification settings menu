#ifndef MSH_NOTIFICATION_SETTINGS_MENU_H
#define MSH_NOTIFICATION_SETTINGS_MENU_H

#include "NotificationManager.h"

#include <istream>
#include <ostream>

class NotificationSettingsMenu
{
public:
    NotificationSettingsMenu(NotificationManager& manager,
                             std::istream& in, std::ostream& out);

    void run();

private:
    void show() const;
    void askPhoneNumber();

    NotificationManager& manager_;
    std::istream& in_;
    std::ostream& out_;
};

#endif
