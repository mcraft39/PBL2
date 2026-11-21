class Computer {
private:
    string Computer_ID;
    string computerName;
    string computerType;

    Money hourlyRate;
    bool available;

public:
    Computer(string, string, string, Money);

    string getID();
    string getName();
    string getType();
    Money getHourlyRate();
    bool isAvailable();

    bool setHourlyRate(Money);

    bool Start();
    bool Stop();

    friend ostream& operator << (ostream&, const Computer&);
};

Computer::Computer(string ID, string name, string type, Money rate)
    : Computer_ID(ID), computerName(name), computerType(type),
      hourlyRate(rate), available(1) {}

string Computer::getID() { return Computer_ID; }
string Computer::getName() { return computerName; }
string Computer::getType() { return computerType; }
Money Computer::getHourlyRate() { return hourlyRate; }
bool Computer::isAvailable() { return available; }

bool Computer::setHourlyRate(Money rate) {
    hourlyRate = rate;
    return 1;
}

bool Computer::Start() {
    if (!available) return 0;
    available = 0;
    return 1;
}

bool Computer::Stop() {
    if (available) return 0;
    available = 1;
    return 1;
}

ostream& operator << (ostream& out, const Computer &me) {
    out << "Ma may: " << me.Computer_ID
        << "\nTen may: " << me.computerName
        << "\nLoai may: " << me.computerType
        << "\nGia moi gio: " << me.hourlyRate
        << "\nTrang thai: " << (me.available ? "Available" : "In Use");

    return out;
}
