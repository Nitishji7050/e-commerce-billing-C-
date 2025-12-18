#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
using namespace std;

struct User {
    string username, email, password;
};

struct Item {
    string name;
    double price;
    int quantity;
};

struct CartItem {
    Item item;
    int qty;
};

vector<Item> loadItems(const string& filename) {
    vector<Item> items;
    ifstream fin(filename);
    string line;
    while (getline(fin, line)) {
        istringstream iss(line);
        Item item;
        iss>>item.name>>item.price>>item.quantity;
        items.push_back(item);
    }
    return items;
}

void saveItems(const string& filename, const vector<Item>& items) {
    ofstream fout(filename);
    for (const auto& item : items) {
        fout<<item.name<<" "<<item.price<<" "<<item.quantity<<"\n";
    }
}

bool registerUser(const string& filename, const User& user) {
    ofstream fout(filename, ios::app);
    fout << user.username << " " << user.email << " " << user.password << "\n";
    return true;
}

bool loginUser(const string& filename, const string& email, const string& password) {
    ifstream fin(filename);
    string line;
    while (getline(fin, line)) {
        istringstream iss(line);
        string u, e, p;
        iss >> u >> e >> p;
        if (e==email && p==password) return true;
    }
    return false;
}

void savePurchase(const string& filename, const string& username, const CartItem& cartItem) {
    ofstream fout(filename, ios::app);
    fout << username << " " << cartItem.item.name << " " << cartItem.item.price << " " << cartItem.qty << "\n";
}

void createReceipt(const string& username, const string& email, const vector<CartItem>& cart) {
    string filename = username + "_receipt.txt";
    ofstream fout(filename);
    fout << "Receipt for: " << username << "\n";
    fout << "Email: " << email << "\n";
    double total = 0;
    fout << "Items Purchased:\n";
    for (const auto& cartItem : cart) {
        fout<<"- "<<cartItem.item.name << " | Price: " << cartItem.item.price << " | Qty: " << cartItem.qty << " | Subtotal: " << cartItem.item.price * cartItem.qty << "\n";
        total += cartItem.item.price * cartItem.qty;
    }
    fout<<"Total: " << total << "\n";
    fout<<"Thank you for your purchase!\n";
}

int main() {
    string usersFile = "users.txt", itemsFile = "items.txt", purchasesFile = "purchases.txt";
    while (true) {
        int choice;
        cout << "1. Register\n2. Login\n3. Exit\nChoose: ";
        cin >> choice;
        if (choice == 3) {
            cout << "Exiting program.\n";
            break;
        }
        if (choice == 1) {
            User user;
            cout<<"Enter username: "; cin>>user.username;
            cout<<"Enter email: "; cin>>user.email;
            cout<<"Enter password: "; cin>>user.password;
            registerUser(usersFile, user);
            cout<<"Registration successful!\n";
            continue;
        }
        string username, password, email;
        cout<<"Enter email:";cin>>email;
        cout<<"Enter password:";cin>>password;
        // Get email for receipt
        ifstream fin(usersFile);
        string line;
        while (getline(fin, line)) {
            istringstream iss(line);
            string u, e, p;
            iss >> u >> e >> p;
            if (u==username) 
            { 
                email=e; break; 
            }
        }
        if (!loginUser(usersFile, email, password)) {
            cout<<"Login failed!\n";
            continue;
        }
        cout<<"Login successful!\n";
        while (true) {
            int itemIdx;
            vector<Item> items = loadItems(itemsFile);
            vector<CartItem> cart;
            while (true) {
                cout << "Available items:\n";
                for (size_t i=0; i<items.size(); ++i) {
                    cout<<i+1<<". "<<items[i].name <<" Price: "<<items[i].price << " Qty: " << items[i].quantity << "\n";
                }
                cout<<"Select item number (0 to final_purchase, -1 to return to menu): ";
        
                cin>>itemIdx;
                if (itemIdx == -1) break;
                if (itemIdx == 0) {
                    if (cart.empty()) {
                        cout << "Cart is empty.\n";
                        continue;
                    }
                    // Update inventory and save purchases
                    for (const auto& cartItem : cart) {
                        for (auto& item : items) {
                            if (item.name == cartItem.item.name) {
                                item.quantity -= cartItem.qty;
                                break;
                            }
                        }
                        savePurchase(purchasesFile, username, cartItem);
                    }
                    saveItems(itemsFile, items);
                    createReceipt(username, email, cart);
                    cout<<"Purchase successful! Receipt created: "<<username << "_receipt.txt\n";
                    break;
                }
                if (itemIdx <1 || itemIdx > items.size()) {
                    cout<<"Invalid selection.\n";
                    continue;
                }
                cout<<"Enter quantity: ";
                int qty;
                cin >> qty;
                if (qty > items[itemIdx-1].quantity) {
                    cout<<"Insufficient quantity.\n";
                    continue;
                }
                CartItem cartItem;
                cartItem.item=items[itemIdx-1];
                cartItem.qty=qty;
                cart.push_back(cartItem);
                cout<<"Added to cart: "<<items[itemIdx-1].name <<" x"<<qty<<"\n";
            }
            if (itemIdx == -1) break;
        }
    }
    return 0;
}
