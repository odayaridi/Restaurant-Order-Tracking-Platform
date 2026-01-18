/**- MenuItem.cpp --------------------------------------------------------

Author: Oday Aridi

This file implements MenuItem member functions.

--------------------------------------------------------------------**/

#include "MenuItem.h"
#include<iostream>
using namespace std;


//-- Default constructor
MenuItem::MenuItem() {
   MenuItem(0,"","",0);
}

//--- Definition of MenuItem constructor that initializes a MenuItem with the specified id, name, description, & price
MenuItem::MenuItem(int id, string name,string description, double price) {
    setId(id);
    setName(name);
    setDescription(description);
    setPrice(price);
}

//--- Mutators
void MenuItem::setId(int id) {
    if(id>0)
        this->id = id;
}

void MenuItem::setName(const string& name) {
    this->name = name;
}

void MenuItem::setDescription(const string& description) {
    this->description = description;
}

void MenuItem::setPrice(double price) {
    if (price > 0) {
        this->price = price;
    }
}

//--- Accessors
int MenuItem::getId() const {
    return id;
}

string MenuItem::getName() const {
    return name;
}

string MenuItem::getDescription() const {
    return description;
}

double MenuItem::getPrice() const {
    return price;
}


//--- Definition of equality comparison operator
bool MenuItem::operator==(const MenuItem& item) const {
    return (this->id == item.id && this->name == item.name && this->price == item.price && this->description==item.description);
}

//--- Definition of assignment operator
MenuItem& MenuItem::operator=(const MenuItem& item) {
    if (this != &item) {
        id = item.id;                       // copies each data member of item into the current MenuItem by assigning the attributes to their new values
        name = item.name;
        price = item.price;
        description = item.description;
    }
    return *this;
}

//--- Definition of display member function
void MenuItem::display(ostream&out) const {
    out << "ID:" << id<<",";
    out << " Name:" << name<<",";
    out << " Description:" << description<<",";
    out << " Price:$" << price<<endl;
}

//--- Definition of operator<< non-member function
ostream&operator<<(ostream&out,const MenuItem & mn) {
    mn.display(out);
    return out;
}
