#include<bits/stdc++.h>
using namespace std;

class Money {
    protected:
        int credit;
    public:
    Money(int credit = 0) : credit(credit) {}
    int get() const { return credit; }
    void set(int amount) { credit = amount; }
    Money& operator += (int amount) { return (credit += amount), *this; }
    Money& operator -= (int amount) { return (credit -= amount), *this; }
    bool operator < (const Money &other) const { return credit < other.credit; }
    bool operator > (const Money &other) const { return credit > other.credit; }
    bool operator <= (const Money &other) const { return credit <= other.credit; }
    bool operator >= (const Money &other) const { return credit >= other.credit; }
    bool operator == (const Money &other) const { return credit == other.credit; }
    bool operator != (const Money &other) const { return credit != other.credit; }
    Money& operator += (const Money &other) { return (credit += other.credit), *this; }
    Money& operator -= (const Money &other) { return (credit -= other.credit), *this; }
    Money operator + (const Money &other) const { return Money(credit + other.credit);}
    Money operator - (const Money &other) const { return Money(credit - other.credit);}

    friend ostream& operator << (ostream&, const Money&);
};  

ostream& operator << (ostream& out, const Money& M) {
    string num;
    int amount = M.credit, cnt = 0;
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
