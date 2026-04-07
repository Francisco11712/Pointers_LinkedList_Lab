#include "Inventory.h"
#include <iostream>
#include <algorithm>
#include <cstring>

// Constructor
Inventory::Inventory() : head(nullptr), count(0) {
    // Initialize empty linked list
}

// Destructor - Important! Clean up dynamically allocated memory
Inventory::~Inventory() {
    Node* current = head;
    Node* nextNode = nullptr;

    // Traverse the list and delete all nodes
    while (current != nullptr) {
        nextNode = current->next;

        // Delete the Book object that the node points to
        delete current->data;

        // Delete the node itself
        delete current;

        current = nextNode;
    }

    head = nullptr;
    count = 0;
}

// Add a book to the inventory (sorted by title alphabetically)
void Inventory::addBook(Book* bookPtr) {
    if (bookPtr == nullptr) {
        std::cout << "Error: Cannot add null book pointer.\n";
        return;
    }

    // Create a new node
    Node* newNode = new Node(bookPtr);

    // Case 1: Empty list - insert at head
    if (head == nullptr) {
        head = newNode;
        count++;
        std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
        return;
    }

    // Case 2: Insert at beginning (new book comes before head alphabetically)
    if (bookPtr->getTitle() < head->data->getTitle()) {
        newNode->next = head;
        head = newNode;
        count++;
        std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
        return;
    }

    // Case 3: Traverse to find insertion point in the middle or end
    Node* current = head;
    Node* previous = nullptr;

    // Find the correct position (maintaining alphabetical order)
    while (current != nullptr && current->data->getTitle() < bookPtr->getTitle()) {
        previous = current;
        current = current->next;
    }

    // Insert the new node
    newNode->next = current;
    previous->next = newNode;
    count++;

    std::cout << "Book '" << bookPtr->getTitle() << "' added to inventory.\n";
}

// Display all books in the inventory
void Inventory::displayAll() const {
    if (head == nullptr) {
        std::cout << "No books in inventory.\n";
        return;
    }

    std::cout << "\n=== INVENTORY CONTENTS ===\n";
    std::cout << "Total books: " << count << "\n\n";

    Node* current = head;
    int index = 1;

    while (current != nullptr) {
        std::cout << "Book #" << index << ":\n";
        current->data->displayInfo();
        current = current->next;
        index++;
    }
    std::cout << "\n";
}

// Remove a book by title
void Inventory::removeBook(const std::string& title) {
    if (head == nullptr) {
        std::cout << "Book '" << title << "' not found in inventory.\n";
        return;
    }

    // Case 1: Remove from head
    if (head->data->getTitle() == title) {
        Node* temp = head;
        head = head->next;

        std::cout << "Removing book: " << temp->data->getTitle() << "\n";
        delete temp->data; // Delete the Book object
        delete temp;       // Delete the node
        count--;
        return;
    }

    // Case 2: Remove from middle or end
    Node* current = head;
    Node* previous = nullptr;

    // Traverse to find the book
    while (current != nullptr && current->data->getTitle() != title) {
        previous = current;
        current = current->next;
    }

    // If book not found
    if (current == nullptr) {
        std::cout << "Book '" << title << "' not found in inventory.\n";
        return;
    }

    // Remove the node
    previous->next = current->next;

    std::cout << "Removing book: " << current->data->getTitle() << "\n";
    delete current->data; // Delete the Book object
    delete current;       // Delete the node
    count--;
}

// Get the number of books
size_t Inventory::getBookCount() const {
    return count;
}

// Search for a book by title
Book* Inventory::findBook(const std::string& title) const {
    Node* current = head;

    while (current != nullptr) {
        if (current->data->getTitle() == title) {
            return current->data;
        }
        current = current->next;
    }

    return nullptr; // Not found
}

// Check if inventory is empty
bool Inventory::isEmpty() const {
    return head == nullptr;
}