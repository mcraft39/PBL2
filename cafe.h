#include <vector>
#include <memory>
#include "user.h"
#include "computer.h"
#include "menu.h"
#include "bill.h"
#include "session.h"
#pragma once

class Cafe {
    private:
        vector<Customer> customers;
        vector<Employee> employees;
        vector<Computer> computers;
        vector<Session> sessions;
        vector<unique_ptr<Bill> > bills;
        Menu menu;
        int billCount, sessionCount;

        string newID(char, int&);
        bool hasDebt(string) const;

    public:
        Cafe() : billCount(0), sessionCount(0) {}

        bool addCustomer(Customer);
        bool addEmployee(Employee);
        bool addComputer(Computer);

        User* findUser(string);
        Customer* findCustomer(string);
        Computer* findComputer(string);
        Session* findSession(string);
        Bill* findBill(string);

        User* login(string, string, Time = Time::now());

        bool topUp(string, Money, Time = Time::now());
        string startSession(string, string, Time = Time::now());
        string endSession(string, Time = Time::now());
        string orderFood(string, string, int, Time = Time::now());
        bool payBill(string);

        Menu& getMenu() { return menu; }
        const vector<Computer>& getComputers() const { return computers; }
        const vector<Session>& getSessions() const { return sessions; }
        const vector<unique_ptr<Bill> >& getBills() const { return bills; }
};

inline string Cafe::newID(char prefix, int &counter) {
    string s = to_string(++counter);
    return string(1, prefix) + string(max(0, 4 - (int)s.size()), '0') + s;
}

inline bool Cafe::hasDebt(string userID) const {
    int n = bills.size();
    for (int i = 0; i < n; i++)
        if (bills[i]->getUserID() == userID && !bills[i]->getStatus()) return 1;
    return 0;
}

inline User* Cafe::findUser(string ID) {
    int n = customers.size(), m = employees.size();
    for (int i = 0; i < n; i++)
        if (customers[i].getID() == ID) return &customers[i];
    for (int i = 0; i < m; i++)
        if (employees[i].getID() == ID) return &employees[i];
    return nullptr;
}

inline Customer* Cafe::findCustomer(string ID) {
    int n = customers.size();
    for (int i = 0; i < n; i++)
        if (customers[i].getID() == ID) return &customers[i];
    return nullptr;
}

inline Computer* Cafe::findComputer(string ID) {
    int n = computers.size();
    for (int i = 0; i < n; i++)
        if (computers[i].getID() == ID) return &computers[i];
    return nullptr;
}

inline Session* Cafe::findSession(string ID) {
    int n = sessions.size();
    for (int i = 0; i < n; i++)
        if (sessions[i].getID() == ID) return &sessions[i];
    return nullptr;
}

inline Bill* Cafe::findBill(string ID) {
    int n = bills.size();
    for (int i = 0; i < n; i++)
        if (bills[i]->getID() == ID) return bills[i].get();
    return nullptr;
}

inline bool Cafe::addCustomer(Customer c) {
    if (c.getID().empty() || findUser(c.getID()) != nullptr) return 0;
    customers.push_back(c);
    return 1;
}

inline bool Cafe::addEmployee(Employee e) {
    if (e.getID().empty() || findUser(e.getID()) != nullptr) return 0;
    employees.push_back(e);
    return 1;
}

inline bool Cafe::addComputer(Computer c) {
    if (c.getID().empty() || findComputer(c.getID()) != nullptr) return 0;
    computers.push_back(c);
    return 1;
}

inline User* Cafe::login(string ID, string pass, Time t) {
    User* u = findUser(ID);
    if (u == nullptr || !u->checkPassword(pass)) return nullptr;
    u->setLastJoined(t);
    return u;
}

inline bool Cafe::topUp(string userID, Money amount, Time t) {
    User* u = findUser(userID);
    if (u == nullptr) return 0;
    unique_ptr<Bill> bill(new TopUpBill(newID('B', billCount), userID, t, amount));
    if (!bill->process(*u)) {
        --billCount;
        return 0;
    }
    bills.push_back(move(bill));
    return 1;
}

inline string Cafe::startSession(string userID, string computerID, Time t) {
    Customer* u = findCustomer(userID);
    Computer* c = findComputer(computerID);
    if (u == nullptr || c == nullptr || !c->isAvailable() || hasDebt(userID)) return "";
    if (u->getWallet() < Money(c->getHourlyRate().get() / 4)) return "";

    int n = sessions.size();
    for (int i = 0; i < n; i++)
        if (sessions[i].getUserID() == userID && sessions[i].isActive()) return "";

    c->Start();
    sessions.push_back(Session(newID('S', sessionCount), userID, computerID, c->getHourlyRate(), t));
    return sessions.back().getID();
}

inline string Cafe::endSession(string sessionID, Time t) {
    Session* s = findSession(sessionID);
    if (s == nullptr || !s->isActive()) return "";
    Customer* u = findCustomer(s->getUserID());
    if (u == nullptr || !s->End(t)) return "";

    Computer* c = findComputer(s->getComputerID());
    if (c != nullptr) c->Stop();

    unique_ptr<PurchaseBill> bill(new PurchaseBill(newID('B', billCount), u->getID(), t, 0));
    bill->addLine(BillLine("Thue may " + s->getComputerID() + " (" + to_string(s->getMinutes()) + " phut)", 1, s->getCost()));
    bill->process(*u);

    string ID = bill->getID();
    bills.push_back(move(bill));
    return ID;
}

inline string Cafe::orderFood(string userID, string itemID, int qty, Time t) {
    Customer* u = findCustomer(userID);
    MenuItem* item = menu.searchItem(itemID);
    if (u == nullptr || item == nullptr || qty <= 0 || item->getStock() < qty) return "";

    unique_ptr<PurchaseBill> bill(new PurchaseBill(newID('B', billCount), userID, t, 0));
    bill->addLine(BillLine(item->getName(), qty, item->getPrice()));
    if (!bill->process(*u)) {
        --billCount;
        return "";
    }
    item->updateStock(-qty);

    string ID = bill->getID();
    bills.push_back(move(bill));
    return ID;
}

inline bool Cafe::payBill(string billID) {
    Bill* b = findBill(billID);
    if (b == nullptr) return 0;
    User* u = findUser(b->getUserID());
    if (u == nullptr) return 0;
    return b->process(*u);
}
