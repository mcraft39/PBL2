#include "money.h"
#pragma once

class Computer {
    private:
        string Computer_ID;
        string computerName;
        string computerType;

        Money hourlyRate;
        bool available;
        bool maintenance;

    public:
        Computer(string, string, string, Money);

        string getID() const;
        string getName() const;
        string getType() const;
        Money getHourlyRate() const;
        bool isAvailable() const;
        bool isMaintenance() const;

        bool setHourlyRate(Money);
        bool setMaintenance(bool);

        bool Start();
        bool Stop();

        friend ostream& operator << (ostream&, const Computer&);
};

inline Computer::Computer(string ID, string name, string type, Money rate)
    : Computer_ID(ID), computerName(name), computerType(type),
      hourlyRate(rate), available(1), maintenance(0) {}

inline string Computer::getID() const { return Computer_ID; }
inline string Computer::getName() const { return computerName; }
inline string Computer::getType() const { return computerType; }
inline Money Computer::getHourlyRate() const { return hourlyRate; }
inline bool Computer::isAvailable() const { return available && !maintenance; }
inline bool Computer::isMaintenance() const { return maintenance; }

inline bool Computer::setHourlyRate(Money rate) {
    if (rate <= 0) return 0;
    hourlyRate = rate;
    return 1;
}

inline bool Computer::setMaintenance(bool state) {
    if (!available) return 0;
    maintenance = state;
    return 1;
}

inline bool Computer::Start() {
    if (!isAvailable()) return 0;
    available = 0;
    return 1;
}

inline bool Computer::Stop() {
    if (available) return 0;
    available = 1;
    return 1;
}

inline ostream& operator << (ostream& out, const Computer &me) {
    out << "Ma may: " << me.Computer_ID
        << "\nTen may: " << me.computerName
        << "\nLoai may: " << me.computerType
        << "\nGia moi gio: " << me.hourlyRate
        << "\nTrang thai: " << (me.maintenance ? "Maintenance" : me.available ? "Available" : "In Use");

    return out;
}
