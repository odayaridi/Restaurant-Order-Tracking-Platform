/**- Stack.cpp --------------------------------------------------------

Authors: Oday Aridi

This file implements Stack member functions.

--------------------------------------------------------------------**/

#include "Stack.h"
#include <fstream>

//--- Definition of Stack constructor that initializes an empty Stack
Stack::Stack() {
myTop=nullptr;
}

//--- Definition of Stack copy constructor that creates a deep copy of an existing Stack
Stack::Stack(const Stack & original)
{
    myTop = nullptr;
    if (!original.empty())
    {
        // Copy first node
        myTop = new Node(original.top());
        // Set pointers to run through the stacks linked lists
        NodePtr lastPtr = myTop,origPtr = original.myTop->next;
        while (origPtr != nullptr)
        {
            lastPtr->next = new Node(origPtr->data);
            lastPtr = lastPtr->next;
            origPtr = origPtr->next;
        }
    }
}

//--- Definition of Stack destructor that deallocates memory used by the Stack
Stack::~Stack() {
    // Set pointers to run through the stack: node to be deallocated and its successor
    NodePtr currPtr = myTop,nextPtr;
    while (currPtr != nullptr)
    {
        nextPtr = currPtr->next;
        delete currPtr;
        currPtr = nextPtr;
    }
}

//--- Definition of assignment operator
const Stack& Stack::operator=(const Stack& rightHandSide) {
    if (this != &rightHandSide) {
        while (!empty()) {
            pop();
        }

        if (!rightHandSide.empty()) {
            myTop = new Node(rightHandSide.top());
            NodePtr lastPtr = myTop;
            NodePtr rhsPtr = rightHandSide.myTop->next;
            while (rhsPtr != nullptr) {     // continue traversing the linked list until rhsPtr becomes NULL
                lastPtr->next = new Node(rhsPtr->data);     // copies the data part of the original list into the new one
                // traverses the list by shifting the pointer from one node to its successor
                lastPtr = lastPtr->next;
                rhsPtr = rhsPtr->next;
            }
        } else {
            myTop = nullptr;    // if original list is empty, then myTop is NULL
        }
    }
    return *this;
}

//--- Definition of empty member function
bool Stack::empty() const {
    return myTop==nullptr;
}

//--- Definition of push member function
void Stack::push(const StackElement &value) {
    NodePtr newPtr = new Node(value);
    if(empty()) {
        myTop = newPtr;         // myTop points to the new node in case stack is empty
    }
    else {
        newPtr->next=myTop;     // otherwise, sets the next part of the new node to point myTop's successor
        myTop =newPtr;          // then sets myTop to point to the new node
    }
}

//--- Definition of pop member function
void Stack::pop() {
if(!empty()) {
    NodePtr delPtr = myTop;     // assigns the node to be deleted to myTop
    myTop = myTop->next;        // moves myTop to its successor
    delete delPtr;              // deletes the first node
}
    else {
        cerr<<"Completed orders is empty, nothing to delete!"<<endl; //Otherwise, display an error message
    }
}

//--- Definition of top()
StackElement Stack::top() const
{
    if (!empty())
        return (myTop->data);   // if list isn't empty, return the data part of the first node

          cout << "No completed orders exist;Returning Garbage!";     // otherwise, display an error message and return garbage value
        StackElement garbage;
        return garbage;

}

//--- Definition of computeTotalRevenue member function
double Stack::computeTotalRevenue() {
        if(empty()) {
            cout<<"There is no completed orders to compute their revenue!"<<endl;
            return 0;   // if list is empty, display error message and return 0
        }
        // otherwise, traverse the list and add get the price of the data part of each node to sum
        double sum=0;
        NodePtr trav = myTop;
        while (trav!=nullptr) {
            sum+=trav->data.getTotalPrice();
            trav=trav->next;
        }
        return sum;
}

//--- Definition of the saveToFile member function
bool Stack::saveToFile(const string& ordersFile) {
    if (empty()) {
        return false;
    }
    ofstream saveFile(ordersFile);
    saveFile << "--- Completed Orders ---" << endl;
    NodePtr trav = myTop;
    while (trav != nullptr) {
        trav->data.display(saveFile);
        trav= trav->next;
    }
    saveFile.close();
    return true;
}


//--- Definition of display member function
void Stack::display(ostream&out) const {
    out<<"--- Completed Orders --- "<<endl;
    if(empty()) {
        out<<"No Completed Orders Exist to Display!"<<endl;
        return;
    }
    // if list is not empty, traverses the list by pointers and displays the data part of each node
    NodePtr trav = myTop;
    while (trav!=nullptr) {
        trav->data.display(out);
        trav=trav->next;
    }
    out<<"Status: Completed"<<endl;
}

//--- Definition of operator<< non-member function
ostream& operator<<(ostream& out, const Stack& s) {
    s.display(out);
    return out;
}
