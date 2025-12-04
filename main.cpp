#include <iostream>
#include "Library.h"

int main() {
    try {
        Library lib;
        
        std::cout << "=== Създаване на библиотека ===\n";

        Author vazov{"Иван Вазов", 1850};
        Author yovkov{"Йордан Йовков", 1880};
        
    
        lib.addBook(Book{"Под игото", vazov, 1894, 25.50, "ISBN-001"});
        lib.addBook(Book{"Немили-недраги", vazov, 1893, 18.90, "ISBN-002"});
        lib.addBook(Book{"Женска царство", yovkov, 1935, 22.00, "ISBN-003"});
        
       
        lib.addMember(Member{"Петър Иванов", "M001", 2023});
        lib.addMember(Member{"Мария Георгиева", "M002", 2024});
        
        std::cout << lib.to_string() << "\n\n";
        
        std::cout << "=== Тест 1: Заемане на книга ===\n";
        if (lib.loanBook("ISBN-001", "M001", "2025-11-03", "2025-11-17")) {
            std::cout << "✓ Успешно заемане\n";
        }
        
        std::cout << "Налична ли е ISBN-001? " 
                  << std::boolalpha << lib.isBookAvailable("ISBN-001") << "\n";
        
        std::cout << "\n=== Тест 2: Заемане на вече заета книга ===\n";
        if (!lib.loanBook("ISBN-001", "M002", "2025-11-04", "2025-11-18")) {
            std::cout << "✓ Правилно отхвърлено (книгата е заета)\n";
        }
        
        std::cout << "\n=== Тест 3: Връщане на книга ===\n";
        if (lib.returnBook("ISBN-001", "M001")) {
            std::cout << "✓ Книгата е върната\n";
        }
        
        std::cout << "Налична ли е ISBN-001 сега? " 
                  << lib.isBookAvailable("ISBN-001") << "\n";
        
        std::cout << "\n=== Тест 4: Търсене по автор ===\n";
        auto books = lib.findByAuthor("Вазов");
        std::cout << "Намерени " << books.size() << " книги на Вазов:\n";
        for (const auto& b : books) {
            std::cout << "  - " << b.to_string() << "\n";
        }
        
        std::cout << "\n=== Тест 5: Проверка за несъществуваща книга ===\n";
        std::cout << "Има ли книга ISBN-999? " << lib.hasBook("ISBN-999") << "\n";
        
        std::cout << "\n=== Статистика ===\n";
        std::cout << "Общ брой създадени книги: " << Book::getTotalBooks() << "\n";
        
     
        std::cout << "\n=== Тест 6: Заем със задължителни дати ===\n";
        lib.loanBook("ISBN-002", "M002", "2025-10-01", "2025-10-15");
        std::cout << "Заемът е създаден успешно\n";
        
    } catch (const std::exception& e) {
        std::cerr << "ГРЕШКА: " << e.what() << "\n";
        return 1;
    }
    
    return 0;
}