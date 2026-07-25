#ifndef BANKACCOUNT_H
#define BANKACCOUNT_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class bankAccount {
protected:
    std::string accountNumber;
    double balance;
    std::vector<std::string> transactionHistory;

public:
    bankAccount();

    void loadFromFile();
    void savetoFile();

    void checkBalance();
    void withdrawMoney();
    void depositMoney();
    void allTransactionHistory();
};

#endif