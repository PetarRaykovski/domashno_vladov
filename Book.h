#pragma once
#include "Author.h"
#include <string>
#include <stdexcept>
#include <utility>

class Book {
    std::string title;
    Author author;
    int year;
    double price;
    std::string isbn;
    static int totalBooks;

public:
    Book() : title(""), author(), year(0), price(0.0), isbn("ISBN-DEFAULT") {
        ++totalBooks;
    }

    Book(std::string t, Author a, int y, double p, std::string i)
        : title(std::move(t)), author(std::move(a)), year(y), 
          price(p), isbn(std::move(i)) {
        if (p < 0) throw std::invalid_argument("Negative price");
        if (isbn.empty()) throw std::invalid_argument("Empty ISBN");
        ++totalBooks;
    }

    ~Book() { --totalBooks; }
    
    Book(const Book& other) : title(other.title), author(other.author),
        year(other.year), price(other.price), isbn(other.isbn) {
        ++totalBooks;
    }

    Book& operator=(const Book& other) {
        if (this != &other) {
            title = other.title;
            author = other.author;
            year = other.year;
            price = other.price;
            isbn = other.isbn;
        }
        return *this;
    }

    const std::string& getTitle() const { return title; }
    const Author& getAuthor() const { return author; }
    int getYear() const { return year; }
    double getPrice() const { return price; }
    const std::string& getISBN() const { return isbn; }

    void setPrice(double p) {
        if (p < 0) throw std::invalid_argument("Negative price");
        price = p;
    }

    void setISBN(const std::string& i) {
        if (i.empty()) throw std::invalid_argument("Empty ISBN");
        isbn = i;
    }

    std::string to_string() const {
        return "\"" + title + "\" от " + author.to_string() + 
               ", ISBN: " + isbn + ", " + std::to_string(price) + " лв.";
    }

    static int getTotalBooks() { return totalBooks; }
};

inline int Book::totalBooks = 0;