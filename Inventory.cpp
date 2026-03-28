#include "Inventory.h"
#include <iostream>

// Constructor
Inventory::Inventory() : head(nullptr) {}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    Node* cur = head;
    while (cur != nullptr) {
        Node* next = cur->next;
        delete cur->data;
        delete cur;
        cur = next;
    }
    head = nullptr;
}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    Node* newNode = new Node(bookPtr);

    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr && cur->data->getTitle() < bookPtr->getTitle()) {
        prev = cur;
        cur = cur->next;
    }
    newNode->next = cur;
    if (prev == nullptr) {
        head = newNode;
    } else {
        prev->next = newNode;
    }

    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books in the inventory
void Inventory::displayAll() const {
    if (head == nullptr) {
        std::cout << "No books in inventory.\n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    std::cout << "Total books: " << getBookCount() << "\n\n";

    size_t index = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        std::cout << "Book #" << (index + 1) << ":\n";
        cur->data->displayInfo();
        ++index;
    }
    std::cout << "\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    Node* prev = nullptr;
    Node* cur = head;
    while (cur != nullptr && cur->data->getTitle() != title) {
        prev = cur;
        cur = cur->next;
    }

    if (cur != nullptr) {
        std::cout << "Removing book: " << cur->data->getTitle() << "\n";
        delete cur->data;
        if (prev == nullptr) {
            head = cur->next;
        } else {
            prev->next = cur->next;
        }
        delete cur;
    } else {
        std::cout << "Book '" << title << "' not found in inventory.\n";
    }
}

// Get the number of books
size_t Inventory::getBookCount() const {
    size_t count = 0;
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        ++count;
    }
    return count;
}

// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    for (Node* cur = head; cur != nullptr; cur = cur->next) {
        if (cur->data->getTitle() == title) {
            return cur->data;
        }
    }
    return nullptr;
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    return head == nullptr;
}