#include <iostream>
#include <vector>
#include <string>
#include <limits>
using namespace std;

// ?? Product Class
class Product {
public:
    int id;
    string name;
    double price;

    Product(int i, string n, double p) {
        id = i;
        name = n;
        price = p;
    }

    void display() const {
        cout << id << "\t" << name << "\t?" << price << endl;
    }
};

// ?? Cart Class
class Cart {
    vector<Product> items;

public:
    void addProduct(const Product &p) {
        items.push_back(p);
        cout << "Product added to cart!\n";
    }

    void showCart() const {
        if (items.empty()) {
            cout << "Cart is empty!\n";
            return;
        }

        double total = 0;
        cout << "\n--- Your Cart ---\n";

        for (size_t i = 0; i < items.size(); i++) {
            const Product &p = items[i];
            cout << p.name << " - ?" << p.price << endl;
            total += p.price;
        }

        cout << "Total Amount: ?" << total << endl;
    }

    void checkout() {
        if (items.empty()) {
            cout << "Cart is empty!\n";
            return;
        }

        double total = 0;
        cout << "\n--- Bill ---\n";

        for (size_t i = 0; i < items.size(); i++) {
            const Product &p = items[i];
            cout << p.name << " - ?" << p.price << endl;
            total += p.price;
        }

        cout << "---------------------\n";
        cout << "Total: ?" << total << endl;
        cout << "Thank you for shopping!\n";

        items.clear(); // clear cart after checkout
    }
};

// ?? User Class
class User {
public:
    string username;

    void login() {
        cout << "Enter username: ";
        cin >> username;
        cout << "Welcome, " << username << "!\n";
    }
};

// ?? Main Function
int main() {
    User user;
    user.login();

    vector<Product> products;
    products.push_back(Product(1, "Laptop", 50000));
    products.push_back(Product(2, "Phone", 20000));
    products.push_back(Product(3, "Headphones", 2000));
    products.push_back(Product(4, "Keyboard", 1500));

    Cart cart;
    int choice;

    do {
        cout << "\n--- Online Shopping Menu ---\n";
        cout << "1. View Products\n";
        cout << "2. Add to Cart\n";
        cout << "3. View Cart\n";
        cout << "4. Checkout\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";

        // ? Fix infinite loop (invalid input)
        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            cout << "\nID\tName\tPrice\n";
            for (size_t i = 0; i < products.size(); i++) {
                products[i].display();
            }
        }

        else if (choice == 2) {
            int id;
            cout << "Enter Product ID: ";

            if (!(cin >> id)) {
                cout << "Invalid Product ID!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            bool found = false;
            for (size_t i = 0; i < products.size(); i++) {
                if (products[i].id == id) {
                    cart.addProduct(products[i]);
                    found = true;
                    break;
                }
            }

            if (!found) {
                cout << "Invalid Product ID!\n";
            }
        }

        else if (choice == 3) {
            cart.showCart();
        }

        else if (choice == 4) {
            cart.checkout();
        }

        else if (choice == 5) {
            cout << "Exiting...\n";
        }

        else {
            cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
