class Bill {
    protected:
        string Bill_ID;
        string User_ID;
        Time CreatedTime;
        Money total;
        bool status;

        virtual bool execute(User& user) = 0;

    public:
        Bill(string ID = "", string userID = "", Time t = Time(), Money amount = 0)
            : Bill_ID(ID), User_ID(userID), CreatedTime(t), total(amount), status(0) {}

        virtual ~Bill() {}

        string getID() const { return Bill_ID; }
        string getUserID() const { return User_ID; }
        Money getTotal() const { return total; }
        Time getCreatedTime() const { return CreatedTime; }
        bool getStatus() const { return status; }

        bool process(User& user);

        friend ostream& operator << (ostream& out, const Bill& B);
};

bool Bill::process(User& user) {
    if (status || user.getID() != User_ID) return 0;
    if (total <= 0) return 0;

    if (!execute(user)) return 0;

    status = 1;
    return 1;
}

ostream& operator << (ostream& out, const Bill& B) {
    out << "Ma hoa don: " << B.Bill_ID
        << "\nMa nguoi dung: " << B.User_ID
        << "\nThoi gian: " << B.CreatedTime
        << "\nTong tien: " << B.total
        << "\nTrang thai: " << (B.status ? "Da thanh toan" : "Chua thanh toan");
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
};

class PurchaseBill : public Bill {
    protected:
        bool execute(User& user) override {
            return user.changeBalance(-total.get());
        }
    public:
        PurchaseBill(string ID = "", string userID = "", Time t = Time(), Money amount = 0)
            : Bill(ID, userID, t, amount) {}
};

/*
ABCD 1,005,000
DCBA 1,234,
765,432,1
567 32,305
*/