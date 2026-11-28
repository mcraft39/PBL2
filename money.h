#include <iostream>
#include <string>
#include <algorithm>
#pragma once
using namespace std;

class Money {
    protected:
        long long credit;
    public:
        Money(long long credit = 0) : credit(credit) {}
        long long get() const { return credit; }
        void set(long long amount) { credit = amount; }
        Money& operator += (long long amount) { return (credit += amount), *this; }
        Money& operator -= (long long amount) { return (credit -= amount), *this; }
        bool operator < (const Money &other) const { return credit < other.credit; }
        bool operator > (const Money &other) const { return credit > other.credit; }
        bool operator <= (const Money &other) const { return credit <= other.credit; }
        bool operator >= (const Money &other) const { return credit >= other.credit; }
        bool operator == (const Money &other) const { return credit == other.credit; }
        bool operator != (const Money &other) const { return credit != other.credit; }
        Money& operator += (const Money &other) { return (credit += other.credit), *this; }
        Money& operator -= (const Money &other) { return (credit -= other.credit), *this; }
        Money operator + (const Money &other) const { return Money(credit + other.credit); }
        Money operator - (const Money &other) const { return Money(credit - other.credit); }
        Money operator * (long long k) const { return Money(credit * k); }

        friend ostream& operator << (ostream&, const Money&);
};

inline ostream& operator << (ostream& out, const Money& M) {
    string num;
    long long amount = M.credit;
    int cnt = 0;
    if (amount < 0) out << "-", amount = -amount;
    do {
        num.push_back(amount % 10 + '0');
        amount /= 10, ++cnt;
        if (amount > 0 && cnt % 3 == 0) num.push_back(',');
    } while (amount != 0);
    reverse(num.begin(), num.end());
    out << num << " VND";
    return out;
}
