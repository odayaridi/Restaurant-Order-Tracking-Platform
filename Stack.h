/**- Stack.h ----------------------------------------------------------
Header file of the class library for the Stack class
that implements a linked list to be used.

Assignment: Restaurant Order Tracking Platform

Authors: Oday Aridi

Basic operations:
    constructor:            Constructs an empty stack
    copy constructor:       Constructs a new object as a copy of an existing stack
    destructor:             Deallocates resources used by the stack
    operator=:              Assigns the contents of one stack to another stack
    empty:                  Checks if a stack is empty
    push:                   Modifies a stack by adding a value at the top
    top:                    Accesses the top stack value; leaves stack unchanged
    pop:                    Modifies stack by removing the value at the top
    computeTotalRevenue:    Computes the total revenue by adding the sum of prices across each node
    display:                Displays all the stack elements
    saveToFile:             Saves details of data members of each completed order found at each node in the stack
    operator<<:             Displays all the stack elements by calling the function display()
Note: Execution terminates if memory isn't available for a stack element.

--------------------------------------------------------------------**/
#include <iostream>
#include "Order.h"
#ifndef STACK_H
#define STACK_H


using namespace std;
typedef Order StackElement;

class Stack {
public:
    /*** Function Members ***/
    /** Constructors **/
    Stack();
    /**----------------------------------------------------------------
    Construct a Stack object.
    Precondition:  None.
    Postcondition: An empty Stack object has been constructed
        (myTop is initialized to a null pointer).
    ----------------------------------------------------------------**/

    Stack(const Stack& original);
    /**----------------------------------------------------------------
    Copy Constructor
    Precondition: original is the stack to be copied and is received as
    a const reference parameter.
    Postcondition: A copy of original has been constructed.
    ----------------------------------------------------------------**/

    /** Destructor **/
    ~Stack();
    /**----------------------------------------------------------------
    Class destructor
    Precondition: None.
    Postcondition: The linked list in the stack has been deallocated.
    ----------------------------------------------------------------**/

    /** Assignment Operator **/
    const Stack& operator=(const Stack& rightHandSide);
    /**----------------------------------------------------------------
    Assignment Operator
    Precondition: rightHandSide is the stack to be assigned and is
    received as a const reference parameter.
    Postcondition: The current stack becomes a copy of rightHandSide
    and a const reference to it is returned.
    ----------------------------------------------------------------**/

    bool empty() const;
    /**----------------------------------------------------------------
    Check if stack is empty.
    Precondition: None.
    Postcondition: Returns true if stack is empty and false otherwise.
    ----------------------------------------------------------------**/

    void push(const StackElement& value);
    /**----------------------------------------------------------------
    Add a value to a stack.
    Precondition: value is to be added to this stack.
    Postcondition: value is added at top of stack regardless of whether
    it is full or empty.
    ----------------------------------------------------------------**/

    void pop();
    /**----------------------------------------------------------------
    Remove value at top of stack (if any).
    Precondition: Stack is nonempty.
    Postcondition: Value at top of stack has been removed, unless the
    stack is empty; in that case, an error message is displayed and
    execution allowed to proceed.
    ----------------------------------------------------------------**/

    StackElement top() const;
    /**----------------------------------------------------------------
    Retrieve value at top of stack (if any).
    Precondition: Stack is nonempty.
    Postcondition: Value at top of stack is returned, unless the stack is
    empty; in that case, an error message is displayed and a "garbage
    value" is returned.
    ----------------------------------------------------------------**/

    double computeTotalRevenue();
    /**----------------------------------------------------------------
    Compute total revenue (if any).
    Precondition: Stack is nonempty.
    Postcondition: Sum of all nodes is returned, unless the stack is
    empty; in that case, an error message is displayed and 0 is returned.
    ----------------------------------------------------------------**/

    bool saveToFile(const string&);
    /**----------------------------------------------------------------
    Save all the completed orders of the Stack to a specified file.
    Precondition: A valid file path is provided.
    Postcondition: Writes all completed orders to the file in a structured format.
    ----------------------------------------------------------------**/

    void display(ostream& out) const;
    /**----------------------------------------------------------------
    Display values stored in the stack.
    Precondition:  ostream out is open.
    Postcondition: Stack's contents, from top down, have been output to out.
   -----------------------------------------------------------------**/

private:
    /** Node class **/
    class Node {
    public:
        /** Node data members **/
        StackElement data;
        Node* next;
        /** Node constructor **/
        Node(StackElement value, Node* link = nullptr)
            : data(value), next(link) {}
        /**------------------------------------------------------------
        Precondition: None.
        Postcondition: A Node has been constructed with value in its data
            part and its next part set to link (default 0).
       -------------------------------------------------------------**/
    };
    typedef Node* NodePtr; // Pointer to a Node object
    /*** Data Members ***/
    NodePtr myTop; // Pointer to the top of the stack
};
ostream& operator<<(ostream& out, const Stack& stack);
// Overloading << operator for Stack class to print its contents
#endif // STACK_H