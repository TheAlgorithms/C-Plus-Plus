/**
 * @file
 * @brief Implementation of a circular linked list.
 * @details Defines and demonstrates the implementation of member functions of
 * the circular linked list, including insertion, display, and search
 * operations.
 * @author [danghai](https://github.com/danghai)
 * @author [Ganesh Revanth](https://github.com/Ganesh-Revanth)
 */
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>

/** Definition of the node as a cll
 */
struct node {
    int data;
    node *next;
};

class cll {
 public:
    cll() = default; /* Default constructer */
    void display();  /* Show the list */

    /******************************************************
     * Useful method for list
     *******************************************************/
    void insert_front(int new_data);  /* Insert a new value at head  */
    void insert_tail(int new_data);   /* Insert a new value at tail */
    int get_size();                   /* Get total element in list */
    bool find_item(int item_to_find); /* Find an item in list */

    /******************************************************
     * Overloading method for list
     *******************************************************/
    int operator*(); /* Returns the info contained in head */
    /* Overload the pre-increment operator.
       The iterator is advanced to the next node. */
    void operator++();

 private:
    node *head = nullptr;
    int total = 0; /* Total element in a list */
};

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
    newNode = new node;  // NOLINT(cppcoreguidelines-owning-memory)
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
    newNode = new node;  // NOLINT(cppcoreguidelines-owning-memory)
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

int main() {
    /* Test CLL */
    std::cout << "----------- Test construct -----------" << '\n';
    cll list1;
    list1.display();
    std::cout << "----------- Test insert front -----------" << '\n';
    list1.insert_front(5);
    std::cout << "After insert 5 at front: " << '\n';
    list1.display();
    std::cout << "After insert 10 3 7 at front: " << '\n';
    list1.insert_front(10);
    list1.insert_front(3);
    list1.insert_front(7);
    list1.display();
    std::cout << "----------- Test insert tail -----------" << '\n';
    std::cout << "After insert 18 19 20 at tail: " << '\n';
    list1.insert_tail(18);
    list1.insert_tail(19);
    list1.insert_tail(20);
    list1.display();
    std::cout << "----------- Test find item -----------" << '\n';
    if (list1.find_item(10)) {
        std::cout << "PASS" << '\n';
    } else {
        std::cout << "FAIL" << '\n';
    }
    if (!list1.find_item(30)) {
        std::cout << "PASS" << '\n';
    } else {
        std::cout << "FAIL" << '\n';
    }
    std::cout << "----------- Test * operator -----------" << '\n';
    int value = *list1;
    std::cout << "Value at *list1: " << value << '\n';
    std::cout << "----------- Test ++ operator -----------" << '\n';
    list1.display();
    ++list1;
    std::cout << "After ++list1: " << '\n';
    list1.display();

    return 0;
}