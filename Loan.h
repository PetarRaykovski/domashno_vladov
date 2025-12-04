#pragma once
#include <string>
#include <stdexcept>

class Loan {
    std::string isbn;
    std::string memberId;
    std::string startDate;
    std::string dueDate;
    bool returned;

public:
    Loan(std::string isbn, std::string memberId, 
         std::string start, std::string due)
        : isbn(std::move(isbn)), memberId(std::move(memberId)),
          startDate(std::move(start)), dueDate(std::move(due)), 
          returned(false) {
        if (dueDate < startDate)
            throw std::invalid_argument("Due date before start date");
    }

    const std::string& getISBN() const { return isbn; }
    const std::string& getMemberId() const { return memberId; }
    const std::string& getStartDate() const { return startDate; }
    const std::string& getDueDate() const { return dueDate; }
    bool isReturned() const { return returned; }

    void markReturned() { returned = true; }

    bool isOverdue(const std::string& today) const {
        return !returned && today > dueDate;
    }

    std::string to_string() const {
        std::string status = returned ? "Върната" : "Активна";
        return "Заем: " + isbn + " от " + memberId + 
               " (" + startDate + " до " + dueDate + ") - " + status;
    }
};