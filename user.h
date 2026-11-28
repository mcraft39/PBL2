#include "mytime.h"
#include "money.h"
#pragma once

class User {
    private:
        string User_ID;
        string username;
        string password;
    protected:
        Money wallet;
        Time dateJoined, lastJoined;
    public:
        User(string, string, string, Money, Time);
        virtual ~User() {}
        string getID() const { return User_ID; }
        string getName() const { return username; }
        Money getWallet() const { return wallet; }
        Time getDateJoined() const { return dateJoined; }
        Time getLastJoined() const { return lastJoined; }
        virtual string getRole() const = 0;
        bool checkPassword(string pass) const { return password == pass; }
        bool setPassword(string, string);
        void setLastJoined(const Time &t) { lastJoined = t; }
        bool changeBalance(long long);
        bool Transaction(User&, long long);
        friend ostream& operator << (ostream&, const User&);
};

inline User::User(string ID, string name, string pass, Money Wallet, Time firstTime)
    : User_ID(ID), username(name), password(pass), wallet(Wallet), dateJoined(firstTime), lastJoined(firstTime)
{}

inline bool User::setPassword(string oldPass, string newPass) {
    if (password != oldPass || newPass.empty()) return 0;
    password = newPass;
    return 1;
}

inline bool User::changeBalance(long long amount) {
    if (wallet.get() + amount < 0) return 0;
    wallet += amount;
    return 1;
}

inline bool User::Transaction(User &receiver, long long amount) {
    if (User_ID == receiver.User_ID || amount <= 0) return 0;
    if (!changeBalance(-amount)) return 0;
    receiver.changeBalance(amount);
    return 1;
}

inline ostream& operator << (ostream& out, const User &me) {
    out << "ID: " << me.User_ID
        << "\nTen: " << me.username
        << "\nVai tro: " << me.getRole()
        << "\nSo tien hien tai: " << me.wallet
        << "\nNgay tham gia: " << me.dateJoined
        << "\nLan dang nhap gan nhat: " << me.lastJoined;
    return out;
}

class Customer : public User {
    public:
        Customer(string ID = "", string name = "", string pass = "", Money Wallet = 0, Time firstTime = Time())
            : User(ID, name, pass, Wallet, firstTime) {}

        string getRole() const override { return "Customer"; }
};

class Employee : public User {
    private:
        string position;
    public:
        Employee(string ID = "", string name = "", string pass = "", string pos = "", Money Wallet = 0, Time firstTime = Time())
            : User(ID, name, pass, Wallet, firstTime), position(pos == "Admin" ? "Admin" : "Employee") {}

        string getRole() const override { return "Employee"; }
        string getPosition() const { return position; }
        bool isAdmin() const { return position == "Admin"; }
        bool setPosition(string pos) {
            if (pos != "Admin" && pos != "Employee") return 0;
            position = pos;
            return 1;
        }
};
