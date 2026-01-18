/**- DynamicArrayList.cpp --------------------------------------------------------

Author: Oday Aridi

This file implements Dynamic Array List member functions.

--------------------------------------------------------------------**/

#include "DynamicArrayList.h"
#include "MenuItem.h"
#include <iostream>
#include <cassert>
#include <algorithm>
#include <fstream>

//--- Definition of DynamicArrayList constructor that initializes a DynamicArrayList
DynamicArrayList::DynamicArrayList(int maxCapacity) {
    myCapacity = maxCapacity;
    mySize = 0;
    myItems = new (nothrow) ElementType[myCapacity];
    assert(myItems!=nullptr);
}

//--- Definition of DynamicArrayList copy constructor that creates a deep copy of an existing DynamicArrayList
DynamicArrayList::DynamicArrayList(const DynamicArrayList &original) {
        mySize=original.mySize;
        myCapacity = original.myCapacity;
        myItems = new(nothrow) ElementType[myCapacity];
        if(myItems!=nullptr) {
            for (int i = 0; i < original.mySize; ++i) {
                myItems[i]=original.myItems[i];
            }
        }
        else {
            cerr<<"Inadequate memory to allocate storage!"<<endl;
        }
}

//--- Definition of DynamicArrayList destructor that deallocates memory used by the DynamicArrayList
DynamicArrayList::~DynamicArrayList() {
    delete[] myItems;
}

//--- Definition of assignment operator
const DynamicArrayList & DynamicArrayList::operator=(const DynamicArrayList & rightHandSide)
{
    if (this != &rightHandSide)                             // checks that rightHandSide != rightHandSide
    {
        if (myCapacity != rightHandSide.myCapacity)         // if true, checks whether myCapacity of current object and
        {                                                   // of rightHandSide are not equal
            delete[] myItems;                               // if true, destructs the current array
            myCapacity = rightHandSide.myCapacity;          // sets myCapacity of current object to rightHandSide's myCapacity
            myItems = new(nothrow) ElementType[myCapacity];

            if (myItems == nullptr)
            {
                cerr << "Inadequate memory to allocate stack"<<endl;
                exit(1);
            }
        }
        mySize = rightHandSide.mySize;
        for(int i = 0; i < mySize; i++)
            myItems[i] = rightHandSide.myItems[i];
    }
    return *this;
}

//--- Definition of isEmpty member function
bool DynamicArrayList::isEmpty() const {
    return mySize==0;
}

//--- Definition of search member function
int DynamicArrayList::search(int id) {
    for (int i = 0; i < mySize; ++i) {
        if (myItems[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

//--- Definition of getSize member function
int DynamicArrayList::getSize() {
    return mySize;
}

//--- Definition of add member function
bool DynamicArrayList::add(const ElementType& item) {
    if (myCapacity == mySize) {     // if array is full
        myCapacity *= 2;
        ElementType* newArray = new ElementType[myCapacity];    // create pointer to new array with doubled capacity
        for (int i = 0; i < mySize; ++i) {
            newArray[i] = myItems[i];
        }
        delete[] myItems;       // deallocates old array
        myItems = newArray;     // makes myItems point to new array instead of old
    }
    myItems[mySize] = item;
    mySize++;
    return true;
}

//--- Definition of remove member function
bool DynamicArrayList::remove(int id) {
    if(isEmpty()) {
        return false;
    }
    int p = search(id);
   if(p==-1)     //If not found
       return false;
    for (int i = p; i < mySize-1; ++i) {
        myItems[i] = myItems[i+1];
    }
    mySize--;
    return true;
}

//--- Definition of clear member function
bool DynamicArrayList::clear() {
    if(isEmpty()) {
        return false;
    }
    delete[] myItems;   // deallocates current myItems array
    myItems = new (nothrow) ElementType[myCapacity];    // new array is allocated to myItems
    assert(myItems != nullptr);
    mySize = 0;     // resets mySize to 0 to indicate empty array
    return true;
}

//--- Definition of exist member function
bool DynamicArrayList::exist(int id) const {
    for (int i = 0; i < mySize; ++i) {
        if (myItems[i].getId() == id) {
            return true;
        }
    }
    return false;
}

//--- Definition of existDescription that checks whether an item with specific description exists
bool DynamicArrayList::existNameDescription(const string &name, const string &desc) {
    string upper_name, upper_desc, item_upper_name, item_upper_desc;

    // Convert name and description to uppercase once for comparison
    upper_name = name;
    upper_desc = desc;
    transform(upper_name.begin(), upper_name.end(), upper_name.begin(), ::toupper);
    transform(upper_desc.begin(), upper_desc.end(), upper_desc.begin(), ::toupper);

    for (int i = 0; i < mySize; ++i) {
        // Retrieve item's name and description
        item_upper_name = myItems[i].getName();
        item_upper_desc = myItems[i].getDescription();

        // Convert both to uppercase for comparison
        transform(item_upper_name.begin(), item_upper_name.end(), item_upper_name.begin(), ::toupper);
        transform(item_upper_desc.begin(), item_upper_desc.end(), item_upper_desc.begin(), ::toupper);

        // Compare both name and description
        if (item_upper_name == upper_name && item_upper_desc == upper_desc) {
            return true;
        }
    }

    return false;
}



//--- Definition of getItemById member function
ElementType DynamicArrayList::getItemById(int id) {
    for (int i = 0; i < mySize; ++i) {      // traverses myItems array
        if (myItems[i].getId() == id) {     // if element at current index has id equal to id to be searched for
            return myItems[i];            // return the element at current index that carries this id
        }
    }
    ElementType garbage;
    return garbage;    // otherwise return garbage
}


//--- Definition of loadFromFile member function
void DynamicArrayList::loadFromFile(const string& itemsFile) {
    ifstream inputFile(itemsFile);     // open the input file stream using the file name itemsFile
    int id;                     // declare variables to hold the details of each MenuItem data member
    string name;
    string description;
    double price;
    while (inputFile >> id) {       // loop to read data from the file until the end is reached
        inputFile.ignore();         // ignore the remainder of the current line
        getline(inputFile, name, ',');          // read the item's name and description,
        getline(inputFile, description, ',');   // stopping at the delimiter (,)
        inputFile >> price;     // read item's price
        inputFile.ignore();
        MenuItem item(id, name, description, price);
        if (!add(item)) {
            cerr << "Error happened!" << endl;
        }
    }
   inputFile.close();
}

//--- Definition of saveToFile member function
void DynamicArrayList::saveToFile(const string& itemsFile) {
    ofstream saveFile(itemsFile);                       // open output file stream to write data into itemsFile
    for (int i = 0; i < mySize; ++i) {                  // traverse elements of array
        saveFile << myItems[i].getId() << ","           // write details of current MenuItem to itemsFile
                << myItems[i].getName() << ","          // with (,) separating each data member
                << myItems[i].getDescription() << ","
                << myItems[i].getPrice() << endl;
    }
    saveFile.close();
}

//--- Definition of display member function
void DynamicArrayList::display(ostream& out) const {
    if (isEmpty()) {    // if list is empty, display error message since there's nothing to display
        out << "Menu is empty, Nothing to display!" << endl;
        return;
    }
    for (int i = 0; i < mySize; ++i) {      // otherwise, traverse the array and output each element
        myItems[i].display(out);
    }
}

//--- Definition of operator<< non-member function
ostream&operator<<(ostream&out,const DynamicArrayList & dl) {
    dl.display(out);
    return out;
}
