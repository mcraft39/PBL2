#include<iostream>
#include<iomanip>
#include<vector>
using namespace std;

class MenuItem {
    string name, id;
    int price, stock;
    public:
    MenuItem(string, string, int, int);
    string getID() const { return id; }
    void getName() const { cout << name << endl; }
    void getPrice() const { cout << price << endl; }
    void getStock() const { cout << stock << endl; }
    friend ostream& operator << (ostream& out, const MenuItem& M) {
        out << left << setw(10) << M.id << setw(20) << M.name << fixed << setprecision(0) << M.price << " VND\n";
        return out;
    }
    void updateStock(int);
};

MenuItem::MenuItem(string id, string name, int price, int stock) : id(id), name(name), price(price), stock(stock) {}

void MenuItem::updateStock(int newStock) {
    this->stock += newStock;
}

class Menu {
    vector<MenuItem> items;
    public:
    void addItem(MenuItem);
    void searchItem(MenuItem);
    void updateItem(MenuItem);
    void deleteItem(MenuItem);
    void displayMenu() const;
    
};

void Menu::addItem(MenuItem item) {
    items.push_back(item);
}
void Menu::addItem(MenuItem item) {
    items.push_back(item);
}

void Menu::displayMenu() const {
    cout << left << setw(10) << "ID" << setw(20) << "Name" << setw(10) << "Price" <<endl;
    int n=items.size();
    for (int i = 0; i < n; i++) {
        cout << items[i];
    }
}