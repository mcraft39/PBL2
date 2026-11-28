#include <iostream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#pragma once
using namespace std;

class Time {
    private:
        int second, minute, hour;
        int day, month, year;
    public:
        Time(int d = 1, int m = 1, int y = 1970, int h = 0, int mi = 0, int s = 0)
            : second(s), minute(mi), hour(h), day(d), month(m), year(y) {}

        static int leap(int y) { return (!(y % 400) ? 1 : !(y % 100) ? 0 : !(y % 4) ? 1 : 0); }
        static int dayCount(int m, int y) {
            return (m == 2 ? (28 + leap(y)) : 30 + ((m < 8 && m % 2) || (m > 7 && !(m % 2))));
        }
        int dayCount() const { return dayCount(month, year); }

        bool valid() const {
            if (year < 1970 || month < 1 || month > 12) return 0;
            if (day < 1 || day > dayCount()) return 0;
            return hour >= 0 && hour < 24 && minute >= 0 && minute < 60 && second >= 0 && second < 60;
        }

        static Time now() {
            time_t t = time(0);
            tm *p = localtime(&t);
            return Time(p->tm_mday, p->tm_mon + 1, p->tm_year + 1900, p->tm_hour, p->tm_min, p->tm_sec);
        }

        long long toSeconds() const {
            long long days = 0;
            for (int y = 1970; y < year; y++) days += 365 + leap(y);
            for (int m = 1; m < month; m++) days += dayCount(m, year);
            days += day - 1;
            return days * 86400 + hour * 3600 + minute * 60 + second;
        }

        static Time convert(long long s) {
            Time t;
            long long days = s / 86400;
            s %= 86400;
            t.hour = s / 3600, t.minute = s % 3600 / 60, t.second = s % 60;
            while (days >= 365 + leap(t.year)) days -= 365 + leap(t.year), t.year++;
            while (days >= dayCount(t.month, t.year)) {
                days -= dayCount(t.month, t.year);
                t.month++;
                if (t.month > 12) t.month = 1, t.year++;
            }
            t.day = days + 1;
            return t;
        }

        long long diffSeconds(const Time &other) const { return toSeconds() - other.toSeconds(); }

        bool operator < (const Time &other) const { return toSeconds() < other.toSeconds(); }
        bool operator > (const Time &other) const { return toSeconds() > other.toSeconds(); }
        bool operator <= (const Time &other) const { return toSeconds() <= other.toSeconds(); }
        bool operator >= (const Time &other) const { return toSeconds() >= other.toSeconds(); }
        bool operator == (const Time &other) const { return toSeconds() == other.toSeconds(); }
        bool operator != (const Time &other) const { return toSeconds() != other.toSeconds(); }

        friend istream& operator >> (istream&, Time&);
        friend ostream& operator << (ostream&, const Time&);
        Time& operator ++ ();
        Time operator ++ (int);
        Time& operator -- ();
        Time operator -- (int);
        void set(char, int);
        int get(char) const;
};

inline istream& operator >> (istream& inp, Time& D) {
    Time T = D;
    cout << "Nhap ngay: "; inp >> T.day;
    cout << "Nhap thang: "; inp >> T.month;
    cout << "Nhap nam: "; inp >> T.year;
    cout << "Nhap gio: "; inp >> T.hour;
    cout << "Nhap phut: "; inp >> T.minute;
    cout << "Nhap giay: "; inp >> T.second;
    if (T.valid()) D = T;
    else inp.setstate(ios::failbit);
    return inp;
}

inline ostream& operator << (ostream& out, const Time& D) {
    out << setfill('0') << setw(2) << D.day << '/' << setw(2) << D.month << '/' << D.year
        << ' ' << setw(2) << D.hour << ':' << setw(2) << D.minute << ':' << setw(2) << D.second
        << setfill(' ');
    return out;
}

inline Time& Time::operator ++ () {
    day++;
    if (day > dayCount()) month++, day = 1;
    if (month > 12) year++, month = 1;
    return *this;
}

inline Time Time::operator ++ (int) {
    Time D = *this;
    ++(*this);
    return D;
}

inline Time& Time::operator -- () {
    day--;
    if (day < 1) {
        month--;
        if (month < 1) year--, month = 12;
        day = dayCount();
    }
    return *this;
}

inline Time Time::operator -- (int) {
    Time D = *this;
    --(*this);
    return D;
}

inline void Time::set(char t, int value) {
    switch (t) {
        case 'd': day = min(dayCount(), max(1, value)); break;
        case 'm': month = min(12, max(1, value)); day = min(day, dayCount()); break;
        case 'y': year = max(1970, value); day = min(day, dayCount()); break;
        case 'h': hour = min(23, max(0, value)); break;
        case 'n': minute = min(59, max(0, value)); break;
        case 's': second = min(59, max(0, value)); break;
        default: break;
    }
}

inline int Time::get(char t) const {
    switch (t) {
        case 'd': return day;
        case 'm': return month;
        case 'y': return year;
        case 'h': return hour;
        case 'n': return minute;
        case 's': return second;
        default: return 0;
    }
}
