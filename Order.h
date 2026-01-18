/**- Order.h ----------------------------------------------------------
Header file of the class library for the Order class.

Assignment: Restaurant Order Tracking Platform

Author: Oday Aridi

Basic operations:
    no-arg constructor      Constructs an empty Order object
    constructor:            Constructs an empty Order object
    copy constructor:       Constructs a new object as a copy of an existing Order object
    destructor:             Deallocates resources used by the object
    operator=:              Assigns the contents of one Order object to another Order object
    getOrderId:             Returns data member orderId
    getCustomerName:        Returns data member customerName
    addItem:                Adds an item at the end of the array
    calculateTotal:         Computes total price of all items in the array
    getTotalPrice:          Returns data member totalPrice
    display:                Displays all the Order object elements
    operator<<:             Displays all the stack elements by calling the function display()
Note: Execution terminates if memory isn't available for an Order element.

--------------------------------------------------------------------**/

#ifndef ORDER_H
#define ORDER_H

#include "MenuItem.h"
#include <string>
#include <iostream>

using namespace std;
typedef MenuItem ElementType;

class Order {
public:
    /*** Function Members ***/
    /** Constructors **/

    Order();
    /**----------------------------------------------------------------
    Construct an empty Order object.
    Precondition: None.
    Postcondition: An empty Order object has been constructed with default values for all data members
    ----------------------------------------------------------------**/

    Order(int id, const string& name);
    /**----------------------------------------------------------------
    Construct an Order object.
    Precondition:  None.
    Postcondition: An empty Order object has been constructed
        (orderId is initialized to id & customerName is initialized to name).
    ----------------------------------------------------------------**/

    /** Destructor **/
    ~Order();
    /**----------------------------------------------------------------
    Class destructor
    Precondition: None.
    Postcondition: The Order object has been deallocated.
    ----------------------------------------------------------------**/

    Order(const Order& other);
    /**----------------------------------------------------------------
    Copy Constructor
    Precondition: other is the Order object to be copied and is received
    as a const reference parameter.
    Postcondition: A copy of other has been constructed.
    ----------------------------------------------------------------**/

    /** Assignment Operator **/
    Order& operator=(const Order& other);
    /**----------------------------------------------------------------
    Assignment Operator
    Precondition: other is the Order object to be assigned and is
    received as a const reference parameter.
    Postcondition: The current Order object becomes a copy of
    other and a reference to it is returned.
    ----------------------------------------------------------------**/

    /** Getters **/
    int getOrderId() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current Order object's data member orderId
    is returned.
    ----------------------------------------------------------------**/

    string getCustomerName() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current Order object's data member customerName
    is returned.
    ----------------------------------------------------------------**/

    bool addItem(const MenuItem& item);
    /**----------------------------------------------------------------
    Adds item of type MenuItem to the Order object.
    Precondition: Array is not full.
    Postcondition: Adds item at the end of the array (at itemCount),
    unless the stack is full; in that case, a new array is created
    with double the capacity, then the item is added after copying all
    of the old elements into the new array.
    ----------------------------------------------------------------**/

    void calculateTotalRevenue();
    /**----------------------------------------------------------------
    Compute total price.
    Precondition: None.
    Postcondition: Sum of all items' prices at each index is returned.
    ----------------------------------------------------------------**/

    double getTotalPrice() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current Order object's total price is returned.
    ----------------------------------------------------------------**/

    void display(ostream&out) const;
    /**----------------------------------------------------------------
    Display values stored in the Order object.
    Precondition:  ostream out is open.
    Postcondition: Order's contents, from top down, have been output to out.
   -----------------------------------------------------------------**/

private:
    ElementType* items; // Pointer to MenuItem object
    /*** Data Members ***/
    int orderId;
    string customerName;
    int capacity;
    int itemCount;
    double totalPrice;
};

ostream&operator<<(ostream&out,const Order& o);
// Overloading << operator for Order class to print its contents
#endif // ORDER_H
