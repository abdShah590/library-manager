#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Book {
    int id;
    std::string title;
    std::string author;
    bool available = true;
};

using Catalogue = std::vector<Book>;

// Read whole lines so a bad number cannot leave input for the next prompt.
bool readNumber(const std::string& prompt, int& value) {
    std::string line;
    std::cout << prompt;
    if (!std::getline(std::cin, line)) return false;
    std::istringstream input(line);
    char extra;
    if (!(input >> value) || (input >> extra)) {
        std::cout << "Enter a whole number.\n";
        return false;
    }
    return true;
}

bool readText(const std::string& prompt, std::string& text) {
    std::cout << prompt;
    if (!std::getline(std::cin, text)) return false;
    const auto first = text.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        std::cout << "This field cannot be blank.\n";
        return false;
    }
    text = text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
    return true;
}

void printBook(const Book& book) {
    std::cout << '#' << book.id << " | " << book.title << " | " << book.author
              << " | " << (book.available ? "Available" : "Issued") << '\n';
}

const Book* findBook(const Catalogue& books, int id) {
    for (const Book& book : books) {
        if (book.id == id) return &book;
    }
    return nullptr;
}

void searchBook(const Catalogue& books) {
    int id;
    if (!readNumber("Search ID: ", id)) return;
    const Book* book = findBook(books, id);
    if (book) printBook(*book);
    else std::cout << "Book not found.\n";
}

void addBook(Catalogue& books) {
    Book book;
    if (!readNumber("New book ID: ", book.id)) return;
    if (book.id <= 0) {
        std::cout << "ID must be positive.\n";
        return;
    }
    if (findBook(books, book.id)) {
        std::cout << "ID already in use.\n";
        return;
    }
    if (!readText("Title: ", book.title) || !readText("Author: ", book.author)) return;
    books.push_back(book);
    std::cout << "Book added.\n";
}

void displayBooks(const Catalogue& books) {
    if (books.empty()) std::cout << "Catalogue is empty.\n";
    for (const Book& book : books) printBook(book);
}

enum class Action { Issue, Return };

void updateLoan(Catalogue& books, Action action) {
    const bool issuing = action == Action::Issue;
    int id;
    if (!readNumber(issuing ? "Issue ID: " : "Return ID: ", id)) return;
    for (Book& book : books) {
        if (book.id != id) continue;
        if (book.available != issuing) {
            std::cout << (issuing ? "Already issued.\n" : "Already available.\n");
            return;
        }
        book.available = !issuing;
        std::cout << (issuing ? "Book issued.\n" : "Book returned.\n");
        return;
    }
    std::cout << "Book not found.\n";
}

int main() {
    Catalogue books;
    while (std::cin) {
        std::cout << "\nLibrary Manager\n"
                  << "1. Add a book\n2. Display all books\n"
                  << "3. Search by ID\n"
                  << "4. Issue a book\n5. Return a book\n"
                  << "0. Exit\n";
        int choice;
        if (!readNumber("Choice: ", choice)) continue;
        switch (choice) {
            case 1: addBook(books); break;
            case 2: displayBooks(books); break;
            case 3: searchBook(books); break;
            case 4: updateLoan(books, Action::Issue); break;
            case 5: updateLoan(books, Action::Return); break;
            case 0: std::cout << "Goodbye.\n"; return 0;
            default: std::cout << "Unknown option.\n";
        }
    }
}
