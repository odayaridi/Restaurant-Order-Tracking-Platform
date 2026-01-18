/**- Queue.h ----------------------------------------------------------
Header file of the class library for the Queue class
that implements a linked list to be used.

Assignment: Restaurant Order Tracking Platform

Author: Oday Aridi

Basic operations:
    constructor:            Constructs an empty queue
    copy constructor:       Constructs a new object as a copy of an existing queue
    destructor:             Deallocates resources used by the queue
    operator=:              Assigns the contents of one queue to another queue
    empty:                  Checks if a queue is empty
    enqueue:                Modifies a queue by adding a value at the back
    front:                  Accesses the top queue value; leaves queue unchanged
    dequeue:                Modifies queue by removing the value at the front
    display:                Displays all the queue elements
    operator<<:             Displays all the queue elements by calling the function display()
Note: Execution terminates if memory isn't available for a queue element.

--------------------------------------------------------------------**/

#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
#include "Order.h"

using namespace std;
typedef Order QueueElement;

class Queue {
public:
    /* Function Members */
    /* Constructors */

    Queue();
    /**----------------------------------------------------------------
    Construct a Queue object.
    Precondition: None.
    Postcondition: An empty Queue object has been constructed.
        (myFront and myBack are initialized to null pointers).
    ----------------------------------------------------------------**/

    Queue(const Queue& original);
    /**----------------------------------------------------------------
    Copy Constructor
    Precondition: original is the queue to be copied and is received
    as a const reference parameter.
    Postcondition: A copy of original has been constructed.
    ----------------------------------------------------------------**/

    /* Destructor */
    ~Queue();
    /**----------------------------------------------------------------
    Class destructor
    Precondition: None.
    Postcondition: The linked list in the queue has been deallocated.
    ----------------------------------------------------------------**/

    /* Assignment Operator */
    const Queue& operator=(const Queue& rightHandSide);
    /**----------------------------------------------------------------
    Assignment Operator
    Precondition: rightHandSide is the queue to be assigned and is
    received as a const reference parameter.
    Postcondition: The current queue becomes a copy of rightHandSide
    and a reference to it is returned.
    ----------------------------------------------------------------**/

    bool empty() const;
    /**----------------------------------------------------------------
    Check if queue is empty.
    Precondition: None.
    Postcondition: Returns true if queue is empty and false otherwise.
    ----------------------------------------------------------------**/

    void enqueue(const QueueElement& value);
    /**----------------------------------------------------------------
    Add a value to a queue.
    Precondition: value is to be added to this queue.
    Postcondition: value is added at back of queue.
    ----------------------------------------------------------------**/

    QueueElement front() const;
    /**----------------------------------------------------------------
    Retrieve value at front of queue (if any).
    Precondition: Queue is nonempty.
    Postcondition: Value at front of queue is returned, unless the queue
    is empty; in that case, an error message is displayed.
    ----------------------------------------------------------------**/

    void dequeue();
    /**----------------------------------------------------------------
    Remove value at front of queue (if any).
    Precondition: Queue is nonempty.
    Postcondition: Value at front of queue has been removed, unless
    queue is empty; in that case, an error message is displayed
    and execution allowed to proceed.
    ----------------------------------------------------------------**/

    void display(ostream& out) const;
    /**----------------------------------------------------------------
    Display values stored in the queue.
    Precondition: ostream out is open.
    Postcondition: Queue's contents, from front to back, have been
    output to out.
    ----------------------------------------------------------------**/


private:
    /* Node class */
    class Node {
    public:
        /* Node data members */
        QueueElement data;
        Node* next;
        /* Node constructor */
        Node(QueueElement value, Node* link = nullptr)
            : data(value), next(link) {}
        /**------------------------------------------------------------
        Precondition: None.
        Postcondition: A Node has been constructed with value in its data
            part and its next part set to link (default 0).
       -------------------------------------------------------------**/
    };

    typedef Node* NodePtr; // Pointer to a Node object
    /* Data Members */
    NodePtr myFront;
    NodePtr myBack;
};
ostream &operator<<(ostream&out,const Queue&q);
// Overloading << operator for Queue class to print its contents
#endif //QUEUE_H

