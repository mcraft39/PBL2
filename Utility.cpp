
#include<bits/stdc++.h>

using namespace std;

class User {
protected:
    int id;
    string username, password, fullName, phone;
    bool status;

public:
    User(int id, string username, string password, string fullName, string phone) {
        this->id = id;
        this->username = username;
        this->password = password;
        this->fullName = fullName;
        this->phone = phone;
        status = true;
    }

    virtual ~User() {}

    int getID() {
        return id;
    }

    string getUsername() {
        return username;
    }

    string getFullName() {
        return fullName;
    }

    string getPhone() {
        return phone;
    }

    bool getStatus() {
        return status;
    }

    void setPhone(string phone) {
        this->phone = phone;
    }

    void changePassword(string password) {
        this->password = password;
    }

    bool login(string username, string password) {
        return status && this->username == username
                     && this->password == password;
    }

    void logout() {
        // Ket thuc phien dang nhap
    }

    void setStatus(bool status) {
        this->status = status;
    }
};

class Customer : public User {
private:
    long long balance;

public:
    Customer(int id, string username, string password,
             string fullName, string phone, long long balance = 0)
        : User(id, username, password, fullName, phone) {
        this->balance = balance;
    }

    long long getBalance() {
        return balance;
    }

    void topUp(long long amount) {
        if (amount > 0) balance += amount;
    }

    bool pay(long long amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    void refund(long long amount) {
        if (amount > 0) balance += amount;
#include<bits/stdc++.h>

using namespace std;

class User {
protected:
    int id;
    string username, password, fullName, phone;
    bool status;

public:
    User(int id, string username, string password, string fullName, string phone) {
        this->id = id;
        this->username = username;
        this->password = password;
        this->fullName = fullName;
        this->phone = phone;
        status = true;
    }

    virtual ~User() {}

    int getID() {
        return id;
    }

    string getUsername() {
        return username;
    }

    string getFullName() {
        return fullName;
    }

    string getPhone() {
        return phone;
    }

    bool getStatus() {
        return status;
    }

    void setPhone(string phone) {
        this->phone = phone;
    }

    void changePassword(string password) {
        this->password = password;
    }

    bool login(string username, string password) {
        return status && this->username == username
                     && this->password == password;
    }

    void logout() {
        // Ket thuc phien dang nhap
    }

    void setStatus(bool status) {
        this->status = status;
    }
};

class Customer : public User {
private:
    long long balance;

public:
    Customer(int id, string username, string password,
             string fullName, string phone, long long balance = 0)
        : User(id, username, password, fullName, phone) {
        this->balance = balance;
    }

    long long getBalance() {
        return balance;
    }

    void topUp(long long amount) {
        if (amount > 0) balance += amount;
    }

    bool pay(long long amount) {
        if (amount <= 0 || amount > balance) return false;
        balance -= amount;
        return true;
    }

    void refund(long long amount) {
        if (amount > 0) balance += amount;
    }
};

class Employee : public User {
private:
    string employeeCode, position;

public:
    Employee(int id, string username, string password,
             string fullName, string phone,
             string employeeCode, string position)
        : User(id, username, password, fullName, phone) {
        this->employeeCode = employeeCode;
        this->position = position;
    }

    string getEmployeeCode() {
        return employeeCode;
    }

    string getPosition() {
        return position;
    }
};

class Admin : public User {
public:
    Admin(int id, string username, string password,
          string fullName, string phone)
        : User(id, username, password, fullName, phone) {}

    void manageUser() {
        // Quan ly tai khoan
    }

    void manageComputer() {
        // Quan ly may tinh
    }

    void manageProduct() {
        // Quan ly san pham
    }
};

class Computer {
private:
    int id;
    string name, category;
    long long hourlyRate;
    bool available;

public:
    Computer(int id, string name, string category, long long hourlyRate) {
        this->id = id;
        this->name = name;
        this->category = category;
        this->hourlyRate = hourlyRate;
        available = true;
    }

    int getID() {
        return id;
    }

    string getName() {
        return name;
    }

    string getCategory() {
        return category;
    }

    long long getHourlyRate() {
        return hourlyRate;
    }

    bool isAvailable() {
        return available;
    }

    void setHourlyRate(long long hourlyRate) {
        if (hourlyRate > 0) this->hourlyRate = hourlyRate;
    }

    bool start() {
        if (!available) return false;
        available = false;
        return true;
    }

    void stop() {
        available = true;
    }
};

class ComputerSession {
private:
    int id, customerID, computerID;
    time_t startTime, endTime;
    long long totalCost;
    bool active;

public:
    ComputerSession(int id, int customerID, int computerID,
                    long long totalCost = 0) {
        this->id = id;
        this->customerID = customerID;
        this->computerID = computerID;
        this->totalCost = totalCost;
        startTime = time(nullptr);
        endTime = 0;
        active = true;
    }

    int getID() {
        return id;
    }

    int getCustomerID() {
        return customerID;
    }

    int getComputerID() {
        return computerID;
    }

    time_t getStartTime() {
        return startTime;
    }

    time_t getEndTime() {
        return endTime;
    }

    long long getTotalCost() {
        return totalCost;
    }

    bool isActive() {
        return active;
    }

    long long calculateDuration() {
        time_t finish = active ? time(nullptr) : endTime;
        return (long long)difftime(finish, startTime) / 60;
    }

    long long calculateCost(long long hourlyRate) {
        return calculateDuration() * hourlyRate / 60;
    }

    void endSession(long long hourlyRate) {
        if (!active) return;

        endTime = time(nullptr);
        totalCost = calculateCost(hourlyRate);
        active = false;
    }
};

public:
    Employee(int id, string username, string password,
             string fullName, string phone,
             string employeeCode, string position)
        : User(id, username, password, fullName, phone) {
        this->employeeCode = employeeCode;
        this->position = position;
    }

    string getEmployeeCode() {
        return employeeCode;
    }

    string getPosition() {
        return position;
    }
};

class Admin : public User {
public:
    Admin(int id, string username, string password,
          string fullName, string phone)
        : User(id, username, password, fullName, phone) {}

    void manageUser() {
        // Quan ly tai khoan
    }

    void manageComputer() {
        // Quan ly may tinh
    }

    void manageProduct() {
        // Quan ly san pham
    }
};

class Computer {
private:
    int id;
    string name, category;
    long long hourlyRate;
    bool available;

public:
    Computer(int id, string name, string category, long long hourlyRate) {
        this->id = id;
        this->name = name;
        this->category = category;
        this->hourlyRate = hourlyRate;
        available = true;
    }

    int getID() {
        return id;
    }

    string getName() {
        return name;
    }

    string getCategory() {
        return category;
    }

    long long getHourlyRate() {
        return hourlyRate;
    }

    bool isAvailable() {
        return available;
    }

    void setHourlyRate(long long hourlyRate) {
        if (hourlyRate > 0) this->hourlyRate = hourlyRate;
    }

    bool start() {
        if (!available) return false;
        available = false;
        return true;
    }

    void stop() {
        available = true;
    }
};

class ComputerSession {
private:
    int id, customerID, computerID;
    time_t startTime, endTime;
    long long totalCost;
    bool active;

public:
    ComputerSession(int id, int customerID, int computerID,
                    long long totalCost = 0) {
        this->id = id;
        this->customerID = customerID;
        this->computerID = computerID;
        this->totalCost = totalCost;
        startTime = time(nullptr);
        endTime = 0;
        active = true;
    }

    int getID() {
        return id;
    }

    int getCustomerID() {
        return customerID;
    }

    int getComputerID() {
        return computerID;
    }

    time_t getStartTime() {
        return startTime;
    }

    time_t getEndTime() {
        return endTime;
    }

    long long getTotalCost() {
        return totalCost;
    }

    bool isActive() {
        return active;
    }

    long long calculateDuration() {
        time_t finish = active ? time(nullptr) : endTime;
        return (long long)difftime(finish, startTime) / 60;
    }

    long long calculateCost(long long hourlyRate) {
        return calculateDuration() * hourlyRate / 60;
    }

    void endSession(long long hourlyRate) {
        if (!active) return;

        endTime = time(nullptr);
        totalCost = calculateCost(hourlyRate);
        active = false;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    return 0;
}
