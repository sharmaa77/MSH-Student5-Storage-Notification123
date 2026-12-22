# My Sweet Home (MSH) – Student 5: Storage and Notification

CENG-464 Design Patterns with C++ – Term Project
Developer: Sharmarke Abdi Ahmed (220201955) – Storage and Notification Developer
Language: C++98 · Build: CMake

## 1. What this module does

| Task | Where in the code |
|---|---|
| Operation log | `Logger` (`include/Logger.h`, `src/Logger.cpp`) |
| Save logs into a file | `Logger::open()` at start, `Logger::log()`, `Logger::close()` at shutdown → `msh_operations.log` |
| Device failure notifications | `FailureSubject`, `DeviceFailureObserver`, `NotificationManager` |
| Simulate SMS notifications | `SmsNotifier` prints `A SMS is sent to <phone>: ...` |
| User notification options | `NotificationManager::setEnabled/toggle`, submenu `NotificationSettingsMenu` |
| Project manual (menu item 8) | `Manual::display()` |
| About information (menu item 9) | `About::display()`, `About::addDeveloper()` |
| Report material | Section 5 of this file |

## 2. Build and run

With CMake:

```
cmake -S . -B build
cmake --build build
cd build
./student5_demo        (Windows: student5_demo.exe)
./student5_tests       (or: ctest)
```

Without CMake (g++ / MinGW):

```
g++ -std=c++98 -Wall -Iinclude src/*.cpp demo/main.cpp -o student5_demo
g++ -std=c++98 -Wall -Iinclude src/*.cpp tests/test_main.cpp -o student5_tests
```

The demo menu: `[1]` simulate a device failure, `[2]` notification options,
`[8]` manual, `[9]` about, `[10]` shutdown. After shutdown, open
`msh_operations.log` to see every operation with date and time.

## 3. Design patterns used

| Pattern | Classes | Why |
|---|---|---|
| Singleton | `Logger` | The whole MSH writes into one log file. Only one `Logger` can exist; every module reaches it with `Logger::instance()`. |
| Observer | `FailureSubject` (subject), `DeviceFailureObserver` (observer), `NotificationManager` (concrete observer) | A device only says "I failed". It does not know who listens or how the user is told. |
| Strategy | `Notifier` (interface), `LogNotifier`, `AlarmNotifier`, `SmsNotifier` | Each notification channel is a separate, interchangeable algorithm. The user chooses which ones are active at run time. |
| Factory Method | `NotifierFactory::create(key, out)` | Creates the right notifier from the menu key (`L`, `A`, `S`). |

## 4. Integration guide (for the integrator and the device developers)

1. Link the library: in the top `CMakeLists.txt`
   `add_subdirectory(student5)` and
   `target_link_libraries(msh msh_storage_notification)`.
2. At start-up of `main`: `Logger::instance().open("msh_operations.log");`
   At shutdown (menu `[10]`): `Logger::instance().close();`
3. Every menu operation writes one line, e.g.
   `Logger::instance().logMenu(2, "Add Device: 3 x Camera");`
4. The `Device` base class inherits from `FailureSubject`:
   `class Device : public FailureSubject { ... };`
   When a device is set inactive / broken, it calls
   `notifyFailure(name, "Camera", "No video signal");`
5. Create one `NotificationManager notifications(std::cout);` and attach it to
   every new device: `device->attachFailureObserver(&notifications);`
   (also to devices copied when several are added at once).
6. Menu `[8]`: `Manual().display(std::cout);`
   Menu `[9]`: `about.display(std::cout);` – call `about.addDeveloper(...)` once
   for every team member at start-up.
7. Notification options: suggested new menu item
   `[11] Notification Settings` → `NotificationSettingsMenu(notifications, std::cin, std::cout).run();`
   (The description says the option is chosen by the user; the menu table
   has no item for it, so the team decides where it goes.)

## 5. Material for the project report

### 5.1 Low-level requirements of this module (traced to high-level requirements)

- LLR-S1: The MSH shall create the operation log file when the system starts. (REQ4)
- LLR-S2: The MSH shall overwrite an old log file from a previous run when it starts. (REQ4)
- LLR-S3: The MSH shall write every menu operation into the log file with date, time, category and description. (REQ4, REQ1)
- LLR-S4: The MSH shall write each log line to the file immediately (flush), so that the log is kept if the program stops unexpectedly. (REQ4)
- LLR-S5: The MSH shall write a closing line and close the log file when the user selects Shutdown. (REQ4)
- LLR-S6: The MSH shall use exactly one logger object for all modules. (REQ4)
- LLR-S7: WHEN a device fails, the device shall notify all attached failure observers with its name, type, reason and time. (REQ9)
- LLR-S8: WHEN a device failure is received, the MSH shall always write it into the operation log. (REQ9, REQ4)
- LLR-S9: The MSH shall support three notification channels: log message, alarm and SMS. (REQ9)
- LLR-S10: The user shall be able to switch each notification channel on and off independently. (REQ9)
- LLR-S11: The MSH shall send a failure only to the channels that are switched on. (REQ9)
- LLR-S12: By default, only the log message channel shall be switched on. (REQ9)
- LLR-S13: The SMS channel shall be simulated by printing "A SMS is sent to <phone>: <message>" on the screen. (REQ9)
- LLR-S14: WHEN the user switches SMS on and no phone number is stored, the MSH shall ask for a phone number. (REQ9)
- LLR-S15: The MSH shall show the current notification options before each choice in the options menu. (REQ9, REQ3)
- LLR-S16: The MSH shall reject unknown keys in the options menu with an error message. (REQ3)
- LLR-S17: WHEN key 8 is pressed, the MSH shall display the manual and then the main menu. (REQ2)
- LLR-S18: The manual shall explain every main menu item, the modes, the security and detection sequences, the notifications and the log file. (REQ2)
- LLR-S19: WHEN key 9 is pressed, the MSH shall display the product name, version, purpose, course and the list of developers with student number and role. (REQ1)
- LLR-S20: All notification messages and the manual shall be printed on the screen. (REQ9, REQ2)

### 5.2 Assignment table row

| Developer | Components | Design patterns |
|---|---|---|
| Sharmarke Abdi Ahmed (220201955) – Storage and Notification | Logger, FailureSubject, DeviceFailureObserver, NotificationManager, Notifier, LogNotifier, AlarmNotifier, SmsNotifier, NotifierFactory, NotificationSettingsMenu, Manual, About | Singleton, Observer, Strategy, Factory Method |

### 5.3 Class diagram of this module

```mermaid
classDiagram
  class Logger {
    <<singleton>>
    -ofstream file_
    +instance()$ Logger&
    +open(path) bool
    +log(category, message)
    +logMenu(item, detail)
    +close()
  }
  class FailureEvent {
    +deviceName
    +deviceType
    +reason
    +time
  }
  class DeviceFailureObserver {
    <<interface>>
    +onDeviceFailure(FailureEvent)*
  }
  class FailureSubject {
    -observers_ : vector~DeviceFailureObserver*~
    +attachFailureObserver(o)
    +detachFailureObserver(o)
    +notifyFailure(name, type, reason)
  }
  class Notifier {
    <<abstract>>
    +notify(FailureEvent)*
    +name()* string
    +key()* char
  }
  class LogNotifier
  class AlarmNotifier
  class SmsNotifier {
    -phone_
    +setPhoneNumber(phone)
  }
  class NotifierFactory {
    +create(key, out)$ Notifier*
  }
  class NotificationManager {
    -notifiers_ : vector~Notifier*~
    -enabled_ : vector~bool~
    +onDeviceFailure(FailureEvent)
    +setEnabled(key, on) bool
    +toggle(key) bool
    +setPhoneNumber(phone)
  }
  class NotificationSettingsMenu {
    +run()
  }
  class Manual {
    +display(out)
  }
  class About {
    -developers_ : vector~Developer~
    +addDeveloper(no, name, role)
    +display(out)
  }
  class Device {
    <<other developers>>
  }

  DeviceFailureObserver <|.. NotificationManager
  FailureSubject <|-- Device
  FailureSubject o--> "*" DeviceFailureObserver : observers
  FailureSubject ..> FailureEvent : creates
  Notifier <|-- LogNotifier
  Notifier <|-- AlarmNotifier
  Notifier <|-- SmsNotifier
  NotifierFactory ..> Notifier : creates
  NotificationManager *--> "3" Notifier : owns
  NotificationManager ..> NotifierFactory : uses
  NotificationManager ..> Logger : uses
  NotificationSettingsMenu --> NotificationManager
  Notifier ..> Logger : uses
  Manual ..> Logger : uses
  About ..> Logger : uses
```


