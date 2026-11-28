#pragma once
#include "user.h"
#include <vector>

struct BillLine {
    string name;
    int quantity;
    Money unitPrice;

    BillLine(string n = "", int q = 0, Money p = 0) : name(n), quantity(q), unitPrice(p) {}
    Money getAmount() const { return unitPrice * quantity; }
};

class Bill {
    protected:
        string Bill_ID;
        string User_ID;
        Time CreatedTime;
        Money total;
        bool status;

        virtual bool execute(User& user) = 0;
        virtual void print(ostream& out) const;

    public:
        Bill(string ID = "", string userID = "", Time t = Time(), Money amount = 0)
            : Bill_ID(ID), User_ID(userID), CreatedTime(t), total(amount), status(0) {}

        virtual ~Bill() {}

        string getID() const { return Bill_ID; }
        string getUserID() const { return User_ID; }
        Money getTotal() const { return total; }
        Time getCreatedTime() const { return CreatedTime; }
        bool getStatus() const { return status; }
        virtual string getType() const = 0;

        bool process(User& user);

        friend ostream& operator << (ostream& out, const Bill& B);
};

inline bool Bill::process(User& user) {
    if (status || user.getID() != User_ID) return 0;
    if (total <= 0) return 0;

    if (!execute(user)) return 0;

    status = 1;
    return 1;
}

inline void Bill::print(ostream& out) const {
    out << "Ma hoa don: " << Bill_ID
        << "\nLoai: " << getType()
        << "\nMa nguoi dung: " << User_ID
        << "\nThoi gian: " << CreatedTime
        << "\nTong tien: " << total
        << "\nTrang thai: " << (status ? "Da thanh toan" : "Chua thanh toan");
}

inline ostream& operator << (ostream& out, const Bill& B) {
    B.print(out);
    return out;
}

class TopUpBill : public Bill {
    protected:
        bool execute(User& user) override {
            return user.changeBalance(total.get());
        }

    public:
        TopUpBill(string ID = "", string userID = "", Time t = Time(), Money amount = 0)
            : Bill(ID, userID, t, amount) {}

        string getType() const override { return "Nap tien"; }
};

class PurchaseBill : public Bill {
    private:
        vector<BillLine> lines;
    protected:
        bool execute(User& user) override {
            return user.changeBalance(-total.get());
        }

        void print(ostream& out) const override {
            Bill::print(out);
            int n = lines.size();
            for (int i = 0; i < n; i++)
                out << "\n  - " << lines[i].name << " x" << lines[i].quantity << ": " << lines[i].getAmount();
        }

    public:
        PurchaseBill(string ID = "", string userID = "", Time t = Time(), Money amount = 0)
            : Bill(ID, userID, t, amount) {}

        string getType() const override { return "Thanh toan"; }
        const vector<BillLine>& getLines() const { return lines; }

        bool addLine(BillLine line) {
            if (status || line.name.empty() || line.quantity <= 0 || line.unitPrice <= 0) return 0;
            lines.push_back(line);
            total += line.getAmount();
            return 1;
        }
};
