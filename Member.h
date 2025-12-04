#pragma once
#include <string>
#include <stdexcept>

class Member {
    std::string name;
    std::string memberId;
    int yearJoined;

public:
    Member() : name(""), memberId(""), yearJoined(0) {}

    Member(std::string n, std::string id, int y)
        : name(std::move(n)), memberId(std::move(id)), yearJoined(y) {
        if (memberId.empty()) throw std::invalid_argument("Empty member ID");
    }

    const std::string& getName() const { return name; }
    const std::string& getMemberId() const { return memberId; }
    int getYearJoined() const { return yearJoined; }

    std::string to_string() const {
        return name + " (ID: " + memberId + ", член от " + 
               std::to_string(yearJoined) + ")";
    }
};