#ifndef INVENTORY_H
#define INVENTORY_H

#include "Book.h"
#include <string>
#include <cstddef> // For size_t

class Inventory {
private:
    // Define the Node structure for our linked list
    struct Node {
        Book* data;
        Node* next;

        // Constructor for convenience
        Node(Book* bookPtr) : data(bookPtr), next(nullptr) {}
    };

    Node* head; // Pointer to the first node in the list
    size_t count; // Track number of books for O(1) getBookCount()

public:
    // Constructor
    // Initializes an empty linked list
    Inventory();

    // Destructor - Clean up dynamically allocated memory
    // Must traverse the linked list and delete all nodes and Book objects
    ~Inventory();

    // Copy constructor and assignment operator (deleted to prevent shallow copying)
    Inventory(const Inventory& other) = delete;
    Inventory& operator=(const Inventory& other) = delete;

    // Add a book to the inventory (sorted by title alphabetically)
    // Traverse the list to find the correct insertion point
    void addBook(Book* bookPtr);

    // Display all books in the inventory
    // Traverse the list from head to tail
    void displayAll() const;

    // Remove a book by title
    // Find the node with matching title, delete the Book, and remove the node
    void removeBook(const std::string& title);

    // Get the number of books
    // Return the count (O(1) operation)
    size_t getBookCount() const;

    // Search for a book by title
    // Traverse the list to find matching title
    Book* findBook(const std::string& title) const;

    // Check if inventory is empty
    bool isEmpty() const;
};

#endif // INVENTORY_H