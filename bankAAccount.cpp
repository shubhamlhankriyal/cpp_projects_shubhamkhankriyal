#ifndef BANKAACCOUNT_H
#define BANKAACCOUNT_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

class bankAAccount {
protected:
    std::string accountNumber;
    double balance;
    std::vector<std::string> transactionHistory;

public:
    bankAAccount() {
        balance = 0.0;
    }

    void loadFromFile() {
        if (accountNumber.empty()) return;
        
        std::ifstream file(accountNumber + "_data.txt");
        if (file.is_open()) {
            file >> balance;
            file.ignore();
            
            std::string line;
            transactionHistory.clear();
            while (std::getline(file, line)) {
                if (!line.empty()) {
                    transactionHistory.push_back(line);
                }
            }
            file.close();
        }
    }

    void savetoFile() {
        if (accountNumber.empty()) return;

        std::ofstream file(accountNumber + "_data.txt");
        if (file.is_open()) {
            file << balance << "\n";
            for (const std::string& trans : transactionHistory) {
                file << trans << "\n";
            }
            file.close();
        }
    }

    void checkBalance() {
        std::cout << "\n----------------------------------\n";
        std::cout << " Current Balance: $" << balance << "\n";
        std::cout << "----------------------------------\n";
    }

    void withdrawMoney() {
        double amount;
        std::cout << "Enter amount to withdraw: $";
        if (!(std::cin >> amount)) {
            std::cout << "Invalid input!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return;
        }

        if (amount <= 0) {
            std::cout << "Invalid amount!\n";
        } else if (amount > balance) {
            std::cout << "Insufficient balance!\n";
        } else {
            balance -= amount;
            std::string record = "Withdrew: $" + std::to_string(amount);
            transactionHistory.push_back(record);
            std::cout << "Successfully withdrew $" << amount << "\n";
            savetoFile();
        }
    }

    void depositMoney() {
        double amount;
        std::cout << "Enter amount to deposit: $";
        if (!(std::cin >> amount)) {
            std::cout << "Invalid input!\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            return;
        }

        if (amount <= 0) {
            std::cout << "Invalid amount!\n";
        } else {
            balance += amount;
            std::string record = "Deposited: $" + std::to_string(amount);
            transactionHistory.push_back(record); // Corrected from push_append
            std::cout << "Successfully deposited $" << amount << "\n";
            savetoFile();
        }
    }

    void allTransactionHistory() {
        std::cout << "\n--- Mini Statement / Transaction History ---\n";
        if (transactionHistory.empty()) {
            std::cout << "No transactions found.\n";
        } else {
            for (const std::string& trans : transactionHistory) {
                std::cout << trans << "\n";
            }
        }
        std::cout << "--------------------------------------------\n";
    }
};

#endif