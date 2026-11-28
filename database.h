
#include "hash_table.h"
#include "user.h"
#include "computer.h"
#include "menu.h"
#include "session.h"
#include "bill.h"
#pragma once

inline string userKey(User* const &p) {
    return p ? p->getID() : "";
}

inline string computerKey(const Computer &p) {
    return p.getID();
}

inline string menuKey(const MenuItem &p) {
    return p.getID();
}

inline string sessionKey(const Session &p) {
    return p.getID();
}

inline string billKey(Bill* const &p) {
    return p ? p->getID() : "";
}

class Database {
    private:
        HashTable<User*> users;
        HashTable<Computer> computers;
        HashTable<MenuItem> menuItems;
        HashTable<Session> sessions;
        HashTable<Bill*> bills;

        bool hasActiveSession(string computerID) const {
            bool found = 0;

            sessions.forEach([&](const Session &s) {
                if (s.getComputerID() == computerID && s.isActive())
                    found = 1;
            });

            return found;
        }

        bool hasUserReference(string userID) const {
            bool found = 0;

            sessions.forEach([&](const Session &s) {
                if (s.getUserID() == userID) found = 1;
            });

            bills.forEach([&](Bill* const &b) {
                if (b && b->getUserID() == userID) found = 1;
            });

            return found;
        }

    public:
        Database()
            : users(userKey), computers(computerKey),
              menuItems(menuKey), sessions(sessionKey), bills(billKey) {}

        ~Database() {
            users.forEach([](User* &p) { delete p; });
            bills.forEach([](Bill* &p) { delete p; });
        }

        Database(const Database&) = delete;
        Database& operator = (const Database&) = delete;

        // USER
        bool addUser(User* p) {
            return p && users.insert(p);
        }

        User* findUser(string id) {
            return users.find(id) ? *users.find(id) : nullptr;
        }

        bool deleteUser(string id) {
            User** p = users.find(id);
            if (!p || hasUserReference(id)) return 0;

            delete *p;
            return users.erase(id);
        }

        // COMPUTER

        bool addComputer(Computer p) {
            return computers.insert(p);
        }

        Computer* findComputer(string id) {
            return computers.find(id);
        }

        bool updateComputer(Computer p) {
            return computers.update(p);
        }

        bool deleteComputer(string id) {
            Computer* p = computers.find(id);
            if (!p || hasActiveSession(id)) return 0;

            return computers.erase(id);
        }

        // MENU
        bool addMenuItem(MenuItem p) {
            return menuItems.insert(p);
        }

        MenuItem* findMenuItem(string id) {
            return menuItems.find(id);
        }

        bool updateMenuItem(MenuItem p) {
            return menuItems.update(p);
        }

        bool deleteMenuItem(string id) {
            return menuItems.erase(id);
        }

        // SESSION

        bool addSession(Session p) {
            if (p.getID().empty() || p.getUserID().empty()
                || p.getComputerID().empty() || p.getHourlyRate() <= 0)
                return 0;

            if (!users.find(p.getUserID())) return 0;

            Computer* pc = computers.find(p.getComputerID());
            if (!pc || !pc->isAvailable()) return 0;

            if (hasActiveSession(p.getComputerID())) return 0;

            if (!pc->Start()) return 0;

            if (!sessions.insert(p)) {
                pc->Stop();
                return 0;
            }

            return 1;
        }

        Session* findSession(string id) {
            return sessions.find(id);
        }

        bool endSession(string id, Time t = Time::now()) {
            Session* s = sessions.find(id);
            if (!s || !s->isActive()) return 0;

            Computer* pc = computers.find(s->getComputerID());
            if (!pc) return 0;

            if (!s->End(t)) return 0;
            return pc->Stop();
        }

        // BILL

        bool addBill(Bill* p) {
            if (!p || p->getID().empty()) return 0;
            if (!users.find(p->getUserID())) return 0;
            if (bills.find(p->getID())) return 0;

            User* u = *users.find(p->getUserID());

            if (!p->process(*u)) return 0;
            if (!bills.insert(p)) return 0;

            return 1;
        }

        Bill* findBill(string id) {
            Bill** p = bills.find(id);
            return p ? *p : nullptr;
        }

        // COUNT

        int userCount() const { return users.getSize(); }
        int computerCount() const { return computers.getSize(); }
        int menuItemCount() const { return menuItems.getSize(); }
        int sessionCount() const { return sessions.getSize(); }
        int billCount() const { return bills.getSize(); }

        // DISPLAY

        template<class F>
        void forEachUser(F func) const {
            users.forEach([&](User* const &p) {
                if (p) func(*p);
            });
        }

        template<class F>
        void forEachComputer(F func) const {
            computers.forEach(func);
        }

        template<class F>
        void forEachMenuItem(F func) const {
            menuItems.forEach(func);
        }

        template<class F>
        void forEachSession(F func) const {
            sessions.forEach(func);
        }

        template<class F>
        void forEachBill(F func) const {
            bills.forEach([&](Bill* const &p) {
                if (p) func(*p);
            });
        }
};
