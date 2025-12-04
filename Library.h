#pragma once
#include "Book.h"
#include "Member.h"
#include "Loan.h"
#include <vector>
#include <string>
#include <algorithm>

class Library {
    std::vector<Book> books;
    std::vector<Member> members;
    std::vector<Loan> loans;

public:
    void addBook(const Book& b) { books.push_back(b); }
    void addMember(const Member& m) { members.push_back(m); }

    bool hasBook(const std::string& isbn) const {
        for (const auto& b : books)
            if (b.getISBN() == isbn) return true;
        return false;
    }

    bool isBookAvailable(const std::string& isbn) const {
        if (!hasBook(isbn)) return false;
        
        for (const auto& loan : loans)
            if (loan.getISBN() == isbn && !loan.isReturned())
                return false;
        return true;
    }

    bool loanBook(const std::string& isbn, const std::string& memberId,
                  const std::string& start, const std::string& due) {
        if (!isBookAvailable(isbn)) return false;
        
       
        bool found = false;
        for (const auto& m : members)
            if (m.getMemberId() == memberId) { found = true; break; }
        if (!found) return false;
        
        loans.emplace_back(isbn, memberId, start, due);
        return true;
    }

    bool returnBook(const std::string& isbn, const std::string& memberId) {
        for (auto& loan : loans) {
            if (loan.getISBN() == isbn && 
                loan.getMemberId() == memberId && 
                !loan.isReturned()) {
                loan.markReturned();
                return true;
            }
        }
        return false;
    }

    std::vector<Book> findByAuthor(const std::string& authorName) const {
        std::vector<Book> result;
        for (const auto& b : books) {
            if (b.getAuthor().getName().find(authorName) != std::string::npos)
                result.push_back(b);
        }
        return result;
    }

    std::string to_string() const {
        int active = 0;
        for (const auto& loan : loans)
            if (!loan.isReturned()) ++active;
        
        return "Библиотека:\n" +
               std::to_string(books.size()) + " книги, " +
               std::to_string(members.size()) + " членове, " +
               std::to_string(active) + " активни заема";
    }
};