cmake_minimum_required(VERSION 3.10)
project(MSH_Storage_Notification CXX)

set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(msh_storage_notification STATIC
    src/Logger.cpp
    src/DeviceFailure.cpp
    src/Notifiers.cpp
    src/NotificationManager.cpp
    src/NotificationSettingsMenu.cpp
    src/InfoScreens.cpp
)
target_include_directories(msh_storage_notification PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(student5_demo demo/main.cpp)
target_link_libraries(student5_demo msh_storage_notification)

enable_testing()
add_executable(student5_tests tests/test_main.cpp)
target_link_libraries(student5_tests msh_storage_notification)
add_test(NAME student5_tests COMMAND student5_tests)
