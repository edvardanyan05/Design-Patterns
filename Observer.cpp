#include <iostream>
#include <vector>

class IBalanceObserver {
public:
    virtual ~IBalanceObserver() = default;
    virtual void onBalanceChanged(int newBalance) = 0;
};

class BankAccount {
public:
    void subscribe(IBalanceObserver* obs) {
        observers_.push_back(obs);
    }

    void deposit(int amount) {
        balance_ += amount;
        for (auto* obs : observers_) {
            obs->onBalanceChanged(balance_);
        }
    }

private:
    int balance_ = 0;
    std::vector<IBalanceObserver*> observers_;
};

class ScreenWidget : public IBalanceObserver {
public:
    void onBalanceChanged(int newBalance) override {
        std::cout << "Screen shows balance: " << newBalance << "\n";
    }
};

class SmsNotifier : public IBalanceObserver {
public:
    void onBalanceChanged(int newBalance) override {
        std::cout << "SMS sent: new balance is " << newBalance << "\n";
    }
};

int main() {
    BankAccount account;
    ScreenWidget screen;
    SmsNotifier sms;

    account.subscribe(&screen);
    account.subscribe(&sms);

    account.deposit(500);
    return 0;
}