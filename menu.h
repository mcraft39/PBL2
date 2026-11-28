#include <vector>
#include <sstream>
#include <iomanip>
#include "money.h"
#pragma once

class MenuItem {
    private:
        string id, name;
        Money price;
        int stock;
    public:
        MenuItem(string, string, Money, int);
        string getID() const { return id; }
        string getName() const { return name; }
        Money getPrice() const { return price; }
        int getStock() const { return stock; }
        bool setPrice(Money);
        bool updateStock(int);
        friend ostream& operator << (ostream& out, const MenuItem& M) {
            ostringstream ss;
            ss << M.price;
            out << left << setw(10) << M.id << setw(20) << M.name << setw(18) << ss.str() << M.stock << right;
            return out;
        }
};

inline MenuItem::MenuItem(string id, string name, Money price, int stock) : id(id), name(name), price(price), stock(stock) {}

inline bool MenuItem::setPrice(Money newPrice) {
    if (newPrice <= 0) return 0;
    price = newPrice;
    return 1;
}

inline bool MenuItem::updateStock(int delta) {
    if (stock + delta < 0) return 0;
    stock += delta;
    return 1;
}

class Menu {
    private:
        vector<MenuItem> items;
        int findIndex(string) const;
    public:
        bool addItem(MenuItem);
        MenuItem* searchItem(string);
        bool updateItem(MenuItem);
        bool deleteItem(string);
        void displayMenu() const;
        const vector<MenuItem>& getItems() const { return items; }
};

inline int Menu::findIndex(string id) const {
    int n = items.size();
    for (int i = 0; i < n; i++)
        if (items[i].getID() == id) return i;
    return -1;
}

inline bool Menu::addItem(MenuItem item) {
    if (item.getID().empty() || findIndex(item.getID()) != -1) return 0;
    if (item.getPrice() <= 0 || item.getStock() < 0) return 0;
    items.push_back(item);
    return 1;
}

inline MenuItem* Menu::searchItem(string id) {
    int i = findIndex(id);
    return i == -1 ? nullptr : &items[i];
}

inline bool Menu::updateItem(MenuItem item) {
    int i = findIndex(item.getID());
    if (i == -1 || item.getPrice() <= 0 || item.getStock() < 0) return 0;
    items[i] = item;
    return 1;
}

inline bool Menu::deleteItem(string id) {
    int i = findIndex(id);
    if (i == -1) return 0;
    items.erase(items.begin() + i);
    return 1;
}

inline void Menu::displayMenu() const {
    cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(18) << "Price" << "Stock" << endl << right;
    int n = items.size();
    for (int i = 0; i < n; i++) {
        cout << items[i] << endl;
    }
}
