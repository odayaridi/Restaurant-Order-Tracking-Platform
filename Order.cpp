/**- Order.cpp --------------------------------------------------------

Author: Oday Aridi

This file implements Order member functions.

--------------------------------------------------------------------**/

#include "Order.h"

//--- no-arg constructor
Order::Order() : orderId(0), customerName(""), capacity(10), itemCount(0), totalPrice(0.0){
}

//--- Definition of Order constructor that initializes an Order with custom values
Order::Order(int id, const string& name)
    : orderId(id), customerName(name), capacity(10), itemCount(0), totalPrice(0.0) {
    items = new MenuItem[capacity];
}

//--- Definition of Order destructor that deallocates memory used by the Order object
Order::~Order() {
    delete[] items;
}

//--- Definition of Order copy constructor that creates a deep copy of an existing Order object
Order::Order(const Order& other): orderId(other.orderId), customerName(other.customerName), capacity(other.capacity),
      itemCount(other.itemCount), totalPrice(other.totalPrice) {
    items = new MenuItem[capacity];
    for (int i = 0; i < itemCount; ++i) {
        items[i] = other.items[i];
    }
}

//--- Definition of assignment operator
Order& Order::operator=(const Order& other) {
    if (this == &other) {       // checks that other == other
        return *this;           // if true, returns the current object
    }
    delete[] items;                         // else, deletes pointer to current array
    orderId = other.orderId;                // and assigns the values of other's data members to the current object
    customerName = other.customerName;
    capacity = other.capacity;
    itemCount = other.itemCount;
    totalPrice = other.totalPrice;

    items = new MenuItem[capacity];
    for (int i = 0; i < itemCount; ++i) {
        items[i] = other.items[i];
    }
    return *this;
}

//--- Definition of addItem()
bool Order::addItem(const MenuItem &item) {
    if (capacity == itemCount) {        // if array is full
        capacity *= 2;                  // double capacity
        ElementType* newArray = new ElementType[capacity];     // create pointer to new array with doubled capacity
        for (int i = 0; i < itemCount; ++i) {                  // copy each element of old array into new array
            newArray[i] = items[i];
        }
        delete[] items;
        items = newArray;
    }
    items[itemCount] = item;
    itemCount++;
    return true;
}

//--- Getter for the Order data member orderId
int Order::getOrderId() const {
    return orderId;
}

//--- Getter for the Order data member customerName
string Order::getCustomerName() const {
    return customerName;
}

// Definition of calculateTotalRevenue member function
void Order::calculateTotalRevenue() {
    totalPrice = 0;
    for (int i = 0; i < itemCount; ++i) {
        totalPrice += items[i].getPrice();    // traverses each element in the array and gets the price and sums it to totalPrice
    }
}

//--- Getter for the Order data member totalPrice
double Order::getTotalPrice() const {
    return totalPrice;
}

//--- Definition of display member function
void Order::display(ostream&out) const {
   out << "Order ID: " << orderId
              << ", Customer: " << customerName << "\nItems:"<<endl;
    for (int i = 0; i < itemCount; ++i) {
       out << "-" << items[i].getName() << " ($" << items[i].getPrice() << ")"<<endl;   // outputs name and price data members
    }
    out<<endl;
}

//--- Definition of operator<< non-member function
ostream&operator<<(ostream&out,const Order& o) {
    o.display(out);
    return out;
}
