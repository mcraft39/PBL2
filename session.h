#include "mytime.h"
#include "money.h"
#pragma once

class Session {
    private:
        string Session_ID;
        string User_ID;
        string Computer_ID;
        Money hourlyRate;
        Time startTime, endTime;
        bool active;

    public:
        Session(string ID = "", string userID = "", string computerID = "", Money rate = 0, Time start = Time())
            : Session_ID(ID), User_ID(userID), Computer_ID(computerID), hourlyRate(rate),
              startTime(start), endTime(start), active(1) {}

        string getID() const { return Session_ID; }
        string getUserID() const { return User_ID; }
        string getComputerID() const { return Computer_ID; }
        Money getHourlyRate() const { return hourlyRate; }
        Time getStartTime() const { return startTime; }
        Time getEndTime() const { return endTime; }
        bool isActive() const { return active; }

        long long getSeconds(Time now = Time::now()) const;
        long long getMinutes(Time now = Time::now()) const;
        Money getCost(Time now = Time::now()) const;

        bool End(Time);

        friend ostream& operator << (ostream&, const Session&);
};

inline long long Session::getSeconds(Time now) const {
    long long last = active ? now.toSeconds() : endTime.toSeconds();
    return max(0LL, last - startTime.toSeconds());
}

inline long long Session::getMinutes(Time now) const {
    return (getSeconds(now) + 59) / 60;
}

inline Money Session::getCost(Time now) const {
    return Money((hourlyRate.get() * getMinutes(now) + 59) / 60);
}

inline bool Session::End(Time t) {
    if (!active || t < startTime) return 0;
    endTime = t;
    active = 0;
    return 1;
}

inline ostream& operator << (ostream& out, const Session &me) {
    out << "Ma phien: " << me.Session_ID
        << "\nMa nguoi dung: " << me.User_ID
        << "\nMa may: " << me.Computer_ID
        << "\nBat dau: " << me.startTime
        << "\nKet thuc: ";
    if (me.active) out << "Dang su dung";
    else out << me.endTime;
    return out;
}
