/**- DynamicArrayList.h ----------------------------------------------------------
Header file of the class library for the DynamicArrayList class
that implements a dynamic array to be used.

Assignment: Restaurant Order Tracking Platform

Author: Oday Aridi

Basic operations:
    constructor:            Constructs an empty DynamicArrayList
    copy constructor:       Constructs a new object as a copy of an existing DynamicArrayList
    destructor:             Deallocates resources used by the DynamicArrayList
    operator=:              Assigns the contents of one DynamicArrayList to another DynamicArrayList
    empty:                  Checks if a DynamicArrayList is empty
    search:                 Returns the index of the occurrence of the id
    getSize:                Returns data member mySize
    add:                    Modifies array by adding the item at the end of myItems array
    remove:                 Modifies array by removing the item at the found index
    getItemById:            Return the item at current index that carries the id passed as parameter
    exist:                  Returns true if item with specified id exists, false otherwise
    existNameDescription    Returns true if item with specified name and description exists, false otherwise
    clear:                  Resets the DynamicArrayList object to empty
    display:                Displays all the DynamicArrayList object elements
    saveToFile:             Saves details of data members of each MenuItem found at each index of array to file
    loadFromFile:           Reads from file values, then creates MenuItem object with read values
    operator<<:             Displays all the DynamicArrayList elements by calling the function display()
Note: Execution terminates if memory isn't available for a DynamicArrayList element.

--------------------------------------------------------------------**/

#include<iostream>
#include"MenuItem.h"

#ifndef DYNAMICARRAYLIST_H
#define DYNAMICARRAYLIST_H
using namespace std;
typedef MenuItem ElementType;

class DynamicArrayList
{
private:
    ElementType* myItems; // Pointer to a MenuItem object
    /*** Data Members ***/
    int myCapacity;
    int mySize;

public:
    /*** Function Members ***/
    /** Constructors **/

    DynamicArrayList(int myCapacity=10);
    /**----------------------------------------------------------------
    Construct a DynamicArrayList object.
    Precondition:  None.
    Postcondition: An empty DynamicArrayList object has been constructed
        (myCapacity is initialized to 10).
    ----------------------------------------------------------------**/

    DynamicArrayList(const DynamicArrayList& original);
    /**----------------------------------------------------------------
    Copy Constructor
    Precondition: original is the DynamicArrayList to be copied and is received
    as a const reference parameter.
    Postcondition: A copy of original has been constructed.
    ----------------------------------------------------------------**/

    /** Destructor **/
    ~DynamicArrayList();
    /**----------------------------------------------------------------
    Class destructor
    Precondition: None.
    Postcondition: The dynamic array has been deallocated.
    ----------------------------------------------------------------**/

    /** Assignment Operator **/
    const DynamicArrayList & operator=(const DynamicArrayList & rightHandSide);
    /**----------------------------------------------------------------
    Assignment Operator
    Precondition: rightHandSide is the DynamicArrayList to be assigned and is
    received as a const reference parameter.
    Postcondition: The current DynamicArrayList becomes a copy of rightHandSide
    and a reference to it is returned.
    ----------------------------------------------------------------**/

    bool isEmpty() const;
    /**----------------------------------------------------------------
    Check if DynamicArrayList is empty.
    Precondition: None.
    Postcondition: Returns true if DynamicArrayList is empty and false otherwise.
    ----------------------------------------------------------------**/

    int search(int id);
    /**----------------------------------------------------------------
    Check for item with specified id.
    Precondition: None.
    Postcondition: Returns index of item in array if found, and -1 otherwise.
    ----------------------------------------------------------------**/

    int getSize();
    /**----------------------------------------------------------------
    Getter Operator
    Precondition: None.
    Postcondition: The current DynamicArrayList object's data member mySize
    is returned.
    ----------------------------------------------------------------**/

    bool add(const ElementType &);
    /**----------------------------------------------------------------
    Add an item to the DynamicArrayList.
    Precondition: Check if DynamicArrayList is full.
    Postcondition: Returns false if item already exists in array,
    and true if item added successfully.
    ----------------------------------------------------------------**/

    bool remove(int id);
    /**----------------------------------------------------------------
    Remove an item from the DynamicArrayList by its id.
    Precondition: Check if DynamicArrayList is empty.
    Postcondition: Returns false if DynamicArrayList is empty,
    and true if item removed successfully.
    ----------------------------------------------------------------**/

    ElementType getItemById(int id);
    /**----------------------------------------------------------------
    Retrieve an item from the DynamicArrayList by its id.
    Precondition: None.
    Postcondition: Returns the ElementType object with the matching id.
    ----------------------------------------------------------------**/

    bool exist(int id) const;
    /**----------------------------------------------------------------
    Check if an item with specified id exists in the DynamicArrayList.
    Precondition: None.
    Postcondition: Returns true if item exists, and false otherwise.
    ----------------------------------------------------------------**/

    bool existNameDescription(const string &name, const string &desc);
    /**----------------------------------------------------------------
    Check if an item with specified name and description exists in the DynamicArrayList.
    Precondition: None.
    Postcondition: Returns true if item exists with a specific name and description, and false otherwise.
    ----------------------------------------------------------------**/

    bool clear();
    /**----------------------------------------------------------------
    Clear all elements from the DynamicArrayList.
    Precondition: Check if DynamicArrayList is empty.
    Postcondition: Returns true if the list is successfully cleared,
    and false if the list was already empty.
    ----------------------------------------------------------------**/

    void display(ostream&out) const;
    /**----------------------------------------------------------------
    Display values stored in the DynamicArrayList.
    Precondition: ostream out is open.
    Postcondition: DynamicArrayList's contents have been output to out.
    ----------------------------------------------------------------**/

    void saveToFile(const string&);
    /**----------------------------------------------------------------
    Save all elements of the DynamicArrayList to a specified file.
    Precondition: A valid file path is provided.
    Postcondition: Writes all elements to the file in a structured format.
    ----------------------------------------------------------------**/

    void loadFromFile(const string& );
    /**----------------------------------------------------------------
    Load elements into the DynamicArrayList from a specified file.
    Precondition: A valid file path containing structured data is provided.
    Postcondition: Populates the list with elements from the file.
    ----------------------------------------------------------------**/

};
ostream&operator<<(ostream&out,const DynamicArrayList & dl);
// Overloading << operator for DynamicArrayList class to print its contents
#endif //DYNAMICARRAYLIST_H