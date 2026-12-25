
#include <iostream>
#include <stdexcept>
using namespace std;

class InvalidAmountException : public runtime_error {
public:
    InvalidAmountException(const string& message)
        : runtime_error(message) {
    }
};

class InsufficientFundsException : public runtime_error {
public:
    InsufficientFundsException(const string& message)
        : runtime_error(message) {
    }
};

class LimitExceededException : public runtime_error {
public:
    LimitExceededException(const string& message)
        : runtime_error(message) {
    }
};

class ATM {
private:
    int balance;
    int dailyLimit;
    int withdrawnToday;

public:
    ATM(int b, int limit) {
        balance = b;
        dailyLimit = limit;
        withdrawnToday = 0;
    }

    void withdraw(int amount) {
        if (amount % 100 != 0) {
            throw InvalidAmountException("Amount must be a multiple of 100!");
        }

        if (amount > balance) {
            throw InsufficientFundsException("Not enough money on balance!");
        }

        if (withdrawnToday + amount > dailyLimit) {
            throw LimitExceededException("Daily withdrawal limit exceeded!");
        }

        balance -= amount;
        withdrawnToday += amount;

        cout << "Withdrawal successful!" << endl;
        cout << "Remaining balance: " << balance << endl;
    }
};

int main() {
    ATM atm(10000, 5000);

    int amount;

    cout << "Enter withdrawal amount: ";
    cin >> amount;

    try {
        atm.withdraw(amount);
    }
    catch (const InvalidAmountException& e) {
        cout << "Error: " << e.what() << endl;
    }
    catch (const InsufficientFundsException& e) {
        cout << "Error: " << e.what() << endl;
    }
    catch (const LimitExceededException& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
