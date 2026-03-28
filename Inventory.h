#ifndef INVENTORY_H
#define INVENTORY_H

#include "Book.h"
#include <string>
#include <cstddef> // For size_t

class Inventory {
private:
    struct Node {
        Book* data;
        Node* next;
        Node(Book* bookPtr) : data(bookPtr), next(nullptr) {}
    };
    Node* head; // nullptr means the list is empty
public:

    // Constructor
    Inventory();

    // Destructor - Clean up dynamically allocated memory (nodes and books)
    ~Inventory();

    // Copy constructor and assignment operator (deleted to prevent shallow copying)
    Inventory(const Inventory& other) = delete;
    Inventory& operator=(const Inventory& other) = delete;

    // Add a book to the inventory (sorted by title alphabetically)
    void addBook(Book* bookPtr);

    // Display all books in the inventory
    void displayAll() const;

    // Remove a book by title
    void removeBook(const std::string& title);

    // Get the number of books
    size_t getBookCount() const;

    // Search for a book by title
    Book* findBook(const std::string& title) const;

    // Check if inventory is empty
    bool isEmpty() const;
};

#endif // INVENTORY_H
