#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class FoodItem {
public:
    int id;
    string name;
    double price;

    FoodItem(int id, string name, double price) {
        this->id = id;
        this->name = name;
        this->price = price;
    }

    void display() {
        cout << left << setw(5) << id << setw(20) << name << "₹" << price << endl;
    }
};

class OrderSystem {
private:
    FoodItem* menu[10];
    int totalItems;
    double totalAmount;

public:
    OrderSystem() {
        totalItems = 0;
        totalAmount = 0;

        menu[0] = new FoodItem(1, "Burger", 120);
        menu[1] = new FoodItem(2, "Pizza", 250);
        menu[2] = new FoodItem(3, "Pasta", 180);
        menu[3] = new FoodItem(4, "French Fries", 100);
        menu[4] = new FoodItem(5, "Cold Coffee", 90);
        menu[5] = new FoodItem(6, "Sandwich", 110);
        menu[6] = new FoodItem(7, "Momos", 80);
        menu[7] = new FoodItem(8, "Ice Cream", 70);
        menu[8] = new FoodItem(9, "Soft Drink", 50);
        menu[9] = new FoodItem(10, "Taco", 130);
    }

    void showMenu() {
        cout << "\n========= FOOD MENU =========\n";
        cout << left << setw(5) << "ID" << setw(20) << "Item" << "Price\n";
        cout << "-----------------------------\n";
        for (int i = 0; i < 10; i++) {
            menu[i]->display();
        }
        cout << "=============================\n";
    }

    void takeOrder() {
        int id, qty;
        char choice;

        ofstream file("orders.txt", ios::app);
        file << "\nNew Order:\n";

        do {
            cout << "\nEnter Item ID to order: ";
            cin >> id;
            cout << "Enter quantity: ";
            cin >> qty;

            if (id >= 1 && id <= 10) {
                double amount = menu[id - 1]->price * qty;
                totalAmount += amount;
                totalItems += qty;

                cout << menu[id - 1]->name << " x " << qty << " added to order. (₹" << amount << ")\n";

                file << menu[id - 1]->name << " x " << qty << " = ₹" << amount << "\n";
            } else {
                cout << "Invalid item ID!\n";
            }

            cout << "\nDo you want to order more? (y/n): ";
            cin >> choice;

        } while (choice == 'y' || choice == 'Y');

        file << "Total Amount: ₹" << totalAmount << "\n--------------------\n";
        file.close();
    }

    void displayBill() {
        cout << "\n=========== BILL ===========\n";
        cout << "Total Items: " << totalItems << endl;
        cout << "Total Amount: ₹" << totalAmount << endl;
        cout << "Thank you for ordering! 😊\n";
        cout << "============================\n";
    }
};

int main() {
    OrderSystem system;
    int choice;

    cout << "=================================\n";
    cout << "   ONLINE FOOD ORDERING SYSTEM   \n";
    cout << "=================================\n";

    do {
        cout << "\n1. Show Menu\n2. Place Order\n3. Exit\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                system.showMenu();
                break;
            case 2:
                system.showMenu();
                system.takeOrder();
                system.displayBill();
                break;
            case 3:
                cout << "Exiting the system. Goodbye!\n";
                break;
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 3);

    return 0;
}
