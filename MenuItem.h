/**- MenuItem.h ----------------------------------------------------------
Header file of the class library for the MenuItem class.

Assignment: Restaurant Order Tracking Platform

Author: Oday Aridi

Basic operations:
    constructor:            Constructs an empty MenuItem
    constructor:            Constructs a new object with user-defined values
    getId:                  Returns data member id
    setId:                  Sets data member id to user-defined id
    getName:                Returns data member name
    setName:                Sets data member id to user-defined name
    getDescription:         Returns data member description
    setDescription:         Sets data member id to user-defined description
    getPrice:               Returns data member price
    setPrice:               Sets data member id to user-defined price
    operator==:             Compares two MenuItem objects for equality based on their data members
    operator=:              Assigns the contents of one MenuItem to another MenuItem
    display:                Displays all the MenuItem data members
    operator<<:             Displays all the MenuItem elements by calling the function display()
Note: Execution terminates if memory isn't available for a MenuItem element.

--------------------------------------------------------------------**/
#ifndef MENUITEM_H
#define MENUITEM_H

#include <iostream>
using namespace std;

class MenuItem {

public:
    /*** Function Members ***/
    /** Constructors **/
    MenuItem();
    /**----------------------------------------------------------------
    Construct a MenuItem object.
    Precondition:  None.
    Postcondition: An empty MenuItem object has been constructed
        (id, name, description, & price have been initialized to 0, "", "", & 0.0 respectively).
    ----------------------------------------------------------------**/

    MenuItem(int id, string name, string description, double price);
    /**----------------------------------------------------------------
    Construct a MenuItem object.
    Precondition:  None.
    Postcondition: A MenuItem object has been constructed with user-defined values
        (id, name, description, & price initialized to the provided parameters).
    ----------------------------------------------------------------**/

    int getId() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member id
    is returned.
    ----------------------------------------------------------------**/

    void setId(int id);
    /**----------------------------------------------------------------
    Setter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member id
    is set to the value in the parameter passed by.
    ----------------------------------------------------------------**/

    string getName() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member name
    is returned.
    ----------------------------------------------------------------**/

    void setName(const string& name);
    /**----------------------------------------------------------------
    Setter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member name
    is set to the value in the parameter passed by.
    ----------------------------------------------------------------**/

    string getDescription() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member description
    is returned.
    ----------------------------------------------------------------**/

    void setDescription(const string&);
    /**----------------------------------------------------------------
    Setter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member
    description is set to the value in the parameter passed by.
    ----------------------------------------------------------------**/

    double getPrice() const;
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member price
    is returned.
    ----------------------------------------------------------------**/

    void setPrice(double price);
    /**----------------------------------------------------------------
    Setter Operator
    Precondition: None.
    Postcondition: The current MenuItem object's data member price
    is set to the value in the parameter passed by.
    ----------------------------------------------------------------**/

    bool operator==(const MenuItem& item) const;
    /**----------------------------------------------------------------
    Equality Operator
    Precondition: None.
    Postcondition: Returns true if both MenuItem objects have the same
    id, name, description, and price, false otherwise.
    ----------------------------------------------------------------**/

    MenuItem& operator=(const MenuItem& item);
    /**----------------------------------------------------------------
    Assignment Operator
    Precondition: item is the MenuItem to be assigned and is
    received as a const reference parameter.
    Postcondition: The current MenuItem becomes a copy of item
    and a reference to it is returned.
    ----------------------------------------------------------------**/

    void display(ostream& out) const;
    /**----------------------------------------------------------------
    Display values stored in the MenuItem.
    Precondition: ostream out is open.
    Postcondition: MenuItem's contents have been output to out.
    ----------------------------------------------------------------**/

private:
    /*** Data Members ***/
    int id;
    string name;
    string description;
    double price;
};
ostream& operator<<(ostream& out, const MenuItem& mn);
// Overloading << operator for MenuItem class to print its contents
#endif // MENUITEM_H
