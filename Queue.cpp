/**- Queue.cpp --------------------------------------------------------

Author: Oday Aridi

This file implements Queue member functions.

--------------------------------------------------------------------**/

#include "Queue.h"

//--- Definition of Queue no-arg constructor
Queue::Queue()
: myFront(nullptr), myBack(nullptr)
{}

//--- Definition of Queue copy constructor that creates a deep copy of an existing Queue
Queue::Queue(const Queue & original)
{
    myFront = myBack = nullptr;
    if (!original.empty())
    {
        // Copy first node
        myFront = myBack = new Node(original.front());
        // Set pointer to run through original's linked list
        NodePtr origPtr = original.myFront->next;
        while (origPtr != nullptr)
        {
            myBack->next = new Node(origPtr->data);
            myBack = myBack->next;
            origPtr = origPtr->next;
        }
    }
}

//--- Definition of Queue destructor that deallocates memory used by the Queue
Queue::~Queue()
{
    // Set pointers to run through the stack: node to be deallocated and its successor
    NodePtr prev = myFront,ptr;
    while (prev != nullptr)
    {
        ptr = prev->next;
        delete prev;
        prev = ptr;
    }
}

//--- Definition of assignment operator
const Queue & Queue::operator=(const Queue & rightHandSide)
{
    if (this != &rightHandSide)     // checks that rightHandSide != rightHandSide
    {
        this->~Queue();     // destructs current Queue
        if (rightHandSide.empty())
            myFront = myBack = nullptr;     // if Queue is empty, myFront and myBack both point to NULL
        else
        {
            // Copy rightHandSide's list
            // Copy first node
            myFront = myBack = new Node(rightHandSide.front());
            NodePtr rhsPtr = rightHandSide.myFront->next;
            while (rhsPtr != nullptr)
            {
                myBack->next = new Node(rhsPtr->data);
                myBack = myBack->next;
                rhsPtr = rhsPtr->next;
            }
        }
    }
    return *this;
}

//--- Definition of empty member function
bool Queue::empty() const
{
    return (myFront == nullptr);
}

//--- Definition of dequeue member function
void Queue::dequeue() {
    if(empty()) {   // if queue is empty, don't continue execution
        return;
    }
    NodePtr delPtr = myFront;
    myFront = myFront->next;
    delete delPtr;
    if (myFront == nullptr)
        myBack = nullptr;
}

//--- Definition of the enqueue member function
void Queue::enqueue(const QueueElement &value) {
    {
        NodePtr newOrderPtr = new Node(value);
        if (empty())
            myFront = myBack = newOrderPtr;
        else
        {
            myBack->next = newOrderPtr;
            myBack = newOrderPtr;
        }
    }
}

//--- Definition of front member function
QueueElement Queue::front() const {
     if (empty()) {
       QueueElement garbage;
        return garbage;
    }
    return myFront->data;
}


//--- Definition of display()
void Queue::display(ostream &out) const {
    out << "--- Active Orders --- " << endl;
    if (empty()) {
        out << "No Active Orders Exist to Display!" << endl;
        return;
    }
    // if list is not empty, traverses the list by pointers and displays the data part of each node
    NodePtr trav = myFront;
    while (trav != nullptr) {
        trav->data.display(out);
        trav = trav->next;
    }
    out << "Status: Pending" << endl;
}

//--- Definition of operator<< non-member function
ostream& operator<<(ostream&out,const Queue &q) {
    q.display(out);
    return out;
}

