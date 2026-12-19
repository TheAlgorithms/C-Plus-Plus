/**
 * @file
 * @brief Implementation of a circular linked list.
 * @details Defines the member functions of the circular linked list,
 * including insertion, display, and search operations.
 */
#include "cll.h"

/* Constructor */
cll::cll() : head(nullptr), total(0) {}
cll::~cll() = default; /* Desstructure, no need to fill */

/* Display a list. and total element */
void cll::display() {
    if (head == nullptr) {
        std::cout << "List is empty !" << '\n';
    } else {
        std::cout << "CLL list: ";
        node *current = head;
        for (int i = 0; i < total; i++) {
            std::cout << current->data << " -> ";
            current = current->next;
        }
        std::cout << head->data << '\n';
        std::cout << "Total element: " << total << '\n';
    }
}

/* List insert a new value at head in list */
void cll::insert_front(int new_data) {
    node *newNode = nullptr;
    newNode = new node; // NOLINT(cppcoreguidelines-owning-memory)
    newNode->data = new_data;
    newNode->next = nullptr;
    if (head == nullptr) {
        head = newNode;
        head->next = head;
    } else {
        node *current = head;
        while (current->next != head) {
            current = current->next;
        }
        newNode->next = head;
        current->next = newNode;
        head = newNode;
    }
    total++;
}

/* List insert a new value at head in list */
void cll::insert_tail(int new_data) {
    node *newNode = nullptr;
    newNode = new node; // NOLINT(cppcoreguidelines-owning-memory)
    newNode->data = new_data;
    newNode->next = nullptr;
    if (head == nullptr) {
        head = newNode;
        head->next = head;
    } else {
        node *current = head;
        while (current->next != head) {
            current = current->next;
        }
        current->next = newNode;
        newNode->next = head;
    }
    total++;
}

/* Get total element in list */
int cll::get_size() { return total; }

/* Return true if the requested item (sent in as an argument)
is in the list, otherwise return false */
bool cll::find_item(int item_to_find) {
    if (head == nullptr) {
        std::cout << "List is empty !" << '\n';
        return false;
    } else {
        node *current = head;
        while (current->next != head) {
            if (current->data == item_to_find) {
                return true;
            }
            current = current->next;
        }
        return false;
    }
}

/* Overloading method*/
int cll::operator*() { return head->data; }

/* Overload the pre-increment operator.
   The iterator is advanced to the next node. */
void cll::operator++() {
    if (head == nullptr) {
        std::cout << "List is empty !" << '\n';
    } else {
        node *current = head;
        while (current->next != head) {
            current = current->next;
        }
        current->next = head->next;
        head = head->next;
    }
    total--;
}
