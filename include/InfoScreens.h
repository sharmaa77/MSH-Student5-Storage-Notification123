#ifndef MSH_INFO_SCREENS_H
#define MSH_INFO_SCREENS_H

#include <ostream>
#include <string>
#include <vector>

class Manual
{
public:
    void display(std::ostream& out) const;
};

struct Developer
{
    std::string studentNumber;
    std::string name;
    std::string role;
};

class About
{
public:
    About();

    void addDeveloper(const std::string& studentNumber,
                      const std::string& name,
                      const std::string& role);

    void setGroupName(const std::string& groupName);
    std::size_t developerCount() const { return developers_.size(); }

    void display(std::ostream& out) const;

private:
    std::string productName_;
    std::string version_;
    std::string course_;
    std::string groupName_;
    std::vector<Developer> developers_;
};

#endif
