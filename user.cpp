#include<iostream>
#include<string>
#include "Money.cpp"
#include "time.cpp"

class User {
private:
    string User_ID;
    string username;
protected:
    Money wallet;
    Time dateJoined, lastJoined;
public:
    User(string, string, Money, Time);
    string getID() { return User_ID; }
    string getName() { return username; }
    Money getWallet() { return wallet; }
    Time getDateJoined() { return dateJoined; }
    Time getLastJoined() { return lastJoined; }
    void setLastJoined(const Time &t) { lastJoined = t; }
    bool changeBalance(int);
    bool Transaction(User&, int);
    friend ostream& operator << (ostream&, const User&);
};

User::User(string ID, string name, Money Wallet, Time firstTime)
    : User_ID(ID), username(name), wallet(Wallet), dateJoined(firstTime), lastJoined(firstTime) 
{}

bool User::changeBalance(int amount) {
    wallet += amount;
    return 1;
}

bool User::Transaction(User &receiver, int amount) {
    if (User_ID == receiver.User_ID) return 0;
    wallet -= amount;
    receiver.wallet += amount;
    return 1;
}

ostream& operator << (ostream& out, const User &me) {
    out << "ID: " << me.User_ID
        << "\nTen: " << me.username
        << "\nSo tien hien tai: " << me.wallet
        << "\nNgay tham gia: " << me.dateJoined
        << "\nLan dang nhap gan nhat: " << me.lastJoined;
    return out;
}

class Customer : public User {
    public:
        Customer(string ID = "", string name = "", Money Wallet = 0, Time firstTime = Time())
            : User(ID, name, Wallet, firstTime) {}
};

class Employee : public User {
    private:
        string position;
        // Admin, employee
    public:
        Employee(string ID = "", string name = "", string pos = "", Money Wallet = 0, Time firstTime = Time())
            : User(ID, name, Wallet, firstTime), position(pos) {}

        string getPosition() const { return position; }
        void setPosition(string pos) { position = pos; }
};