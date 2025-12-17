#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>

enum class BookType {
    FICTION,    // Художественная
    TECHNICAL   // Техническая
};

class Book {
private:
    std::string author;
    std::string title;
    BookType type;

public:
    Book(const std::string& author, const std::string& title, BookType type) {
        // Проверка на пустые значения
        if (author.empty()) {
            throw std::invalid_argument("Автор не может быть пустым!");
        }
        if (title.empty()) {
            throw std::invalid_argument("Название книги не может быть пустым!");
        }
        
        this->author = author;
        this->title = title;
        this->type = type;
    }

    std::string getAuthor() const { return author; }
    std::string getTitle() const { return title; }
    BookType getType() const { return type; }

    std::string getTypeString() const {
        return (type == BookType::FICTION) ? "Художественная" : "Техническая";
    }

    void display() const {
        std::cout << "Автор: " << author 
                  << ", Название: \"" << title 
                  << "\", Тип: " << getTypeString() << std::endl;
    }
};

// Класс библиотеки
class Library {
private:
    std::vector<std::unique_ptr<Book>> books;

public:
    // Метод для добавления книги
    void addBook(const std::string& author, const std::string& title, BookType type) {
        try {
            books.push_back(std::make_unique<Book>(author, title, type));
            std::cout << "Книга добавлена: \"" << title << "\"" << std::endl;
        } catch (const std::invalid_argument& e) {
            std::cout << "Ошибка добавления книги: " << e.what() << std::endl;
        }
    }

    void displayAllBooks() const {
        if (books.empty()) {
            std::cout << "Библиотека пуста!" << std::endl;
            return;
        }

        std::cout << "\n=== СОДЕРЖАНИЕ БИБЛИОТЕКИ ===" << std::endl;
        for (size_t i = 0; i < books.size(); ++i) {
            std::cout << i + 1 << ". ";
            books[i]->display();
        }
        std::cout << "=============================" << std::endl;
    }

    size_t getBookCount() const {
        return books.size();
    }

    void findBooksByAuthor(const std::string& author) const {
        std::cout << "\nПоиск книг автора \"" << author << "\":" << std::endl;
        bool found = false;
        
        for (const auto& book : books) {
            if (book->getAuthor() == author) {
                book->display();
                found = true;
            }
        }
        
        if (!found) {
            std::cout << "Книги автора не найдены." << std::endl;
        }
    }

    // Метод для фильтрации книг по типу
    void filterBooksByType(BookType type) const {
        std::string typeStr = (type == BookType::FICTION) ? "художественных" : "технических";
        std::cout << "\nСписок " << typeStr << " книг:" << std::endl;
        bool found = false;
        
        for (const auto& book : books) {
            if (book->getType() == type) {
                book->display();
                found = true;
            }
        }
        
        if (!found) {
            std::cout << typeStr << " книг не найдено." << std::endl;
        }
    }
};

void demonstrateLibrary() {
    Library library;

    std::cout << "=== ЗАПОЛНЕНИЕ БИБЛИОТЕКИ НОВЫМИ КНИГАМИ ===" << std::endl;

    library.addBook("Джордж Оруэлл", "1984", BookType::FICTION);
    library.addBook("Рэй Брэдбери", "451 градус по Фаренгейту", BookType::FICTION);
    library.addBook("Джоан Роулинг", "Гарри Поттер и философский камень", BookType::FICTION);
    library.addBook("Джон Толкин", "Властелин Колец", BookType::FICTION);
    library.addBook("Фрэнк Герберт", "Дюна", BookType::FICTION);
    library.addBook("Стивен Кинг", "Сияние", BookType::FICTION);

    library.addBook("Эндрю Таненбаум", "Современные операционные системы", BookType::TECHNICAL);
    library.addBook("Томас Кормен", "Алгоритмы: построение и анализ", BookType::TECHNICAL);
    library.addBook("Роберт Лафоре", "Структуры данных и алгоритмы в C++", BookType::TECHNICAL);
    library.addBook("Мартин Фаулер", "Рефакторинг: улучшение существующего кода", BookType::TECHNICAL);
    library.addBook("Эрик Фримен", "Паттерны проектирования", BookType::TECHNICAL);
    library.addBook("Калеб Докси", "Освой самостоятельно C++ за 21 день", BookType::TECHNICAL);

    std::cout << "\nПопытка добавить некорректную книгу:" << std::endl;
    library.addBook("", "Таинственная книга", BookType::FICTION);

    library.addBook("Анонимный писатель", "", BookType::TECHNICAL);

    library.displayAllBooks();

    std::cout << "\n=== ПОИСК И ФИЛЬТРАЦИЯ ===" << std::endl;
    library.findBooksByAuthor("Джордж Оруэлл");
    library.findBooksByAuthor("Томас Кормен");
    
    library.filterBooksByType(BookType::FICTION);
    library.filterBooksByType(BookType::TECHNICAL);

    std::cout << "\nОбщее количество книг в библиотеке: " << library.getBookCount() << std::endl;
}

int main() {
    try {
        demonstrateLibrary();
    } catch (const std::exception& e) {
        std::cerr << "Произошла ошибка: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}