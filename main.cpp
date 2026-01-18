/**************************
* "Main.cpp" file (tester file for the project)
 * Assignment: Restaurant Order Tracking Platform
 *
 *
 * Author: Oday Aridi
 *
 * Date of Last Update: 27/11/2024
 *
 * Description:This project implements a Restaurant Order Management System in C++ with distinct admin functionalities.
 * Administrators can manage the menu by adding, deleting, displaying and resetting menu items, as well as adding ,
 * deleting, displaying and also processing orders in order for later to compute the total revenue from the sold orders.
 * Orders are managed through a queue for pending orders and a stack for completed ones,
 * with all changes automatically saved to respective text files.
 * The system is interactive, file-driven, and utilizes custom dynamic arrays, dynamic array list, stack,and queues data
 * structures for efficient management.
***************************/

#include <iostream>
#include <fstream>
#include "DynamicArrayList.h"
#include "Queue.h"
#include "Stack.h"
using namespace std;

//Exits the program but first checks whether the menu items is not empty before saving it
void exitProgram(DynamicArrayList&list) {
    if (!list.isEmpty())
        list.saveToFile("menu.txt");
    else {
        cout<<"Nothing to save, there is no items in the menu"<<endl;
    }
    cout << "Exiting the program... Goodbye!" << endl;
}

//Save completed orders if they exist
void saveCompletedOrders(Stack & completedOrders) {
    if (completedOrders.saveToFile("completed_orders.txt")) {
        cout << "Saving completed orders to file..." << endl;
        cout << "Orders saved successfully!" << endl;
    } else {
        cout << "No completed orders exist to save them!" << endl;
    }
}

//Compute total revenue only for completed orders
void computeTotalRevenue(Stack & completedOrders) {
    if (!completedOrders.empty()) {
        Stack tempCompletedOrders = completedOrders;
        cout << "--- Total Revenue ---" << endl;
        while (!tempCompletedOrders.empty()) { //Extract the orders to start displaying them and calculating the revenue
            Order order = tempCompletedOrders.top();
            cout << "Order " << order.getOrderId() << ": $" << order.getTotalPrice() << endl;
            tempCompletedOrders.pop();
        }
        cout << "Total Sold: $" << completedOrders.computeTotalRevenue() << endl;
    } else {
        cout << "No completed orders exist to compute their total revenue!" << endl;
    }
    cout << endl;
}

// Delete active orders if they exist
void deleteOrder(Queue & pendingOrders) {
    if (!pendingOrders.empty()) {
        pendingOrders.dequeue();
        cout << "Order deleted successfully!" << endl;
    } else {
        cout << "No active orders to delete!" << endl;
    }
    cout << endl;
}

//Display active orders and completed orders if exist
void displayOrders(Queue & pendingOrders,Stack & completedOrders) {
    pendingOrders.display(cout);
    if (!completedOrders.empty())
        completedOrders.display(cout);
    cout << endl;
}

//Process active orders
void processOrder(Queue & pendingOrders,Stack & completedOrders) {
    if (!pendingOrders.empty()) {
        Order completeOrder = pendingOrders.front();
        cout << "Processing order for " << completeOrder.getCustomerName() << "..." << endl;
        pendingOrders.dequeue();
        completedOrders.push(completeOrder);
        cout << "Order processed successfully!" << endl;
    } else {
        cout << "Sorry, No active orders exist to process!" << endl;
    }
    cout << endl;
}

//Add new order iff the administrators enter valid items ids present in the menu
void addOrder(int &order_id,Queue & pendingOrders,DynamicArrayList &list) {
    string customerName;
    bool correct;
    int itemId;
    bool checkEnteredItems = false;
    cin.ignore();
    do {
        cout << "Enter customer name: ";
        getline(cin, customerName);
        if (customerName.empty()) {
            cout << "Customer name cannot be empty. Please enter a valid name!" << endl;
        }
    } while (customerName.empty());
    Order newOrder(++order_id, customerName);
    cout << "Enter item ID(s) (0 to finish): ";
    do {
        correct = false;
        cin >> itemId;
        if (itemId == 0) {
            if (!checkEnteredItems) { //The user can't proceed without entering any item id
                cout << "You must add at least one valid item ID to continue the order!" << endl;
                cout << "Enter valid item(s) ID(s) (0 to finish): ";
                continue;
            }
            break;
        }
        while (!list.exist(itemId)) {
            cout << "Invalid, Item does not exist to order it!" << endl;
            correct = true;
            break;
        }
        if (correct) {      //Let the user repeat the process if he entered invalid id
            cout << "Enter valid item(s) ID(s) (0 to finish): ";
            continue;
        }
        MenuItem item = list.getItemById(itemId);
        newOrder.addItem(item);
        checkEnteredItems = true;
    } while (true);

    newOrder.calculateTotalRevenue();
    pendingOrders.enqueue(newOrder);
    cout << "Order added successfully!" << endl;
    cout << endl;
}


//Clear all menu items if items exist
void clearMenu(DynamicArrayList &list) {
    if (list.clear()) {         //Check if there are items in the menu to clear
        cout << "Menu successfully cleared!" << endl;
    } else {
        cout << "Nothing to clear; the menu is already empty!" << endl;
    }
    cout << endl;
}


// Delete items present in the menus with valid ids
void deleteItem(DynamicArrayList &list) {
    if (!list.isEmpty()) {
        int id;
        cout << "Enter ID: ";
        cin >> id;
        while (!list.remove(id)) {
            cout << "Item does not exist to delete!" << endl;
            cout << "Repeat the process again!" << endl;
            cout << "Enter ID: ";
            cin >> id;
        }
        cout << "Item removed successfully." << endl;
    } else {
        cout << "List is empty, No items exist to delete!" << endl;
    }
cout << endl;
}


//Add items with valid and non-same descriptions because items may have same name and different descriptions
void addItem(DynamicArrayList &list,int id) {
    string name;
    double price;
    string description;
    cin.ignore();
    do {
        cout << "Enter Name: ";
        getline(cin, name);
        if (name.empty()) { //Force the user to enter his name
            cout << "You did not enter your name. Please enter a valid name!" << endl;
        }
    } while (name.empty());
    do {
        cout << "Enter Description: ";
        getline(cin, description);
        /*
        Check whether the user enters the description and whether he/she is entering the same item again
         */
        if (description.empty()) {
            cout << "You did not enter the description. Please enter a valid description." << endl;
        } else if (list.existNameDescription(name,description)) {
            cout << "Failed to add item (Item with the same name and description already exists!)." << endl;
        }
    } while (description.empty() || list.existNameDescription(name,description));
    cout << "Enter Price: ";
    cin >> price;
    while (price <= 0) {
        cout << "Invalid price. Price must be a positive number!" << endl;
        cout << "Re enter a valid price: ";
        cin >> price;
    }
    ElementType e(++id, name, description, price);
    list.add(e);
    cout << "Item added successfully." << endl;
    cout << endl;
}

//Display menu items if exist
void displayItems(DynamicArrayList&list) {
    list.display(cout);
    cout << endl;
}


//Helper method to display menu
void displayMenu() {
    cout << "1. Display Menu" << endl;
    cout << "2. Add Menu Item" << endl;
    cout << "3. Delete Menu Item" << endl;
    cout << "4. Reset Menu" << endl;
    cout << "5. Add New Order" << endl;
    cout << "6. Process Next Order" << endl;
    cout << "7. Display Orders" << endl;
    cout << "8. Delete Order" << endl;
    cout << "9. Calculate Total Amount of Sold Orders" << endl;
    cout << "10. Save Completed Orders to File" << endl;
    cout << "11. Exit" << endl;
    cout << "Enter your choice: ";
}

int main() {
    DynamicArrayList list;
    Queue pendingOrders;
    Stack completedOrders;
    int choice,order_id=0;
    list.loadFromFile("menu.txt");
    cout << "--- Restaurant Order Management System ---" << endl;
    do {
        displayMenu();
        cin >> choice;
        switch (choice) {
            case 1:
                displayItems(list);
                break;
            case 2:
                addItem(list,list.getSize());
                break;
            case 3:
                deleteItem(list);
                break;
            case 4:
                clearMenu(list);
                break;
            case 5:
                addOrder(order_id,pendingOrders,list);
                break;
            case 6:
                processOrder(pendingOrders,completedOrders);
                break;
            case 7:
                displayOrders(pendingOrders,completedOrders);
                break;
            case 8:
                deleteOrder(pendingOrders);
                break;
            case 9:
                computeTotalRevenue(completedOrders);
                break;
            case 10:
                saveCompletedOrders(completedOrders);
                break;
            case 11:
                exitProgram(list);
                break;
            default:
                cout << "Invalid choice! Re enter a valid choice:" << endl;
                cout << endl;
                break;
        }
    } while (choice != 11);

    return 0;
}
