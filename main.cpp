
#include<bits/stdc++.h>
#include "database.h"
using namespace std;

signed main() {
    Database db;
    // USER
    db.addUser(new Customer("U001", "An", "123", 100000, Time::now()));
    db.addUser(new Employee("E001", "Binh", "456", "Admin", 0, Time::now()));
    // COMPUTER
    db.addComputer(Computer("PC001", "May 1", "Gaming", 10000));
    db.addComputer(Computer("PC002", "May 2", "Office", 5000));

    // MENU
    db.addMenuItem(MenuItem("M001", "Nuoc suoi", 10000, 50));
    db.addMenuItem(MenuItem("M002", "Mi goi", 15000, 30));

    // SESSION
    Session s("S001", "U001", "PC001", 10000, Time::now());

    cout << "Add session: " << db.addSession(s) << '\n';

    // END SESSION
    cout << "End session: " << db.endSession("S001") << '\n';

    // TOP UP BILL
    Bill *b1 = new TopUpBill("B001", "U001", Time::now(), 50000);
    cout << "Add top up bill: " << db.addBill(b1) << '\n';

    // PURCHASE BILL
    PurchaseBill *b2 = new PurchaseBill("B002", "U001", Time::now());
    b2->addLine(BillLine("Nuoc suoi", 2, 10000));
    b2->addLine(BillLine("Mi goi", 1, 15000));

    cout << "Add purchase bill: " << db.addBill(b2) << '\n';

    User *u = db.findUser("U001");

    if (u) cout << "\n" << *u << '\n';

    cout << "\nBill B002:\n";
    Bill *p = db.findBill("B002");

    if (p) cout << *p << '\n';

    cout << "\nTotal users: " << db.userCount();
    cout << "\nTotal computers: " << db.computerCount();
    cout << "\nTotal sessions: " << db.sessionCount();
    cout << "\nTotal bills: " << db.billCount();
}
