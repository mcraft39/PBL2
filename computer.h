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

