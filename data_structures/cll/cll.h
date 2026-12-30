/**
 * @file
 * @brief Simple data structure CLL (Circular Linear Linked List)
 **/
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>

#ifndef CLL_H
#define CLL_H

/** Definition of the node as a cll
 */
struct node {
    int data;
    node* next;
};

class cll {
 public:
    cll(); /* Construct without parameter */
    ~cll();
    cll(const cll&) = delete;
    cll& operator=(const cll&) = delete;
    cll(cll&&) = delete;
    cll& operator=(cll&&) = delete;
    void display(); /* Show the list */

    /* Useful methods for list */
    void insert_front(int new_data);  /* Insert a new value at head  */
    void insert_tail(int new_data);   /* Insert a new value at tail */
    int get_size();                   /* Get total element in list */
    bool find_item(int item_to_find); /* Find an item in list */

    /* Overloading methods for list */
    int operator*(); /* Returns the info contained in head */
    /* Overload the pre-increment operator.
       The iterator is advanced to the next node. */
    void operator++();

 private:
    node* head;
    int total; /* Total element in a list */
};
#endif
