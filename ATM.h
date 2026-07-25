#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include "bankAAccount.h"

class ATM : public bankAAccount {
private:
    std::string atmCardNumber;
    std::string atmPin;
    std::string atmExpiryDate;
    std::string atmCVV;

public:
    void MainMenuATM();
    void checkATMCard();
};

void ATM::MainMenuATM() {
    int choice = 0;
    loadFromFile();

    do {
        std::cout << "\n----------------------------------\n";
        std::cout << " Enter 1 for Check Balance \n";
        std::cout << " Enter 2 for Withdraw Money from ATM \n";
        std::cout << " Enter 3 for Deposit Money to ATM \n";
        std::cout << " Enter 4 for Mini Statement \n";
        std::cout << " Enter 5 for Logout \n";
        std::cout << "----------------------------------\n";
        std::cout << " Enter your choice: ";
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number.\n";
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }
        std::cin.ignore();

        #ifdef _WIN32
            system("cls");
        #else
            system("clear");
        #endif

        switch (choice) {
            case 1:
                checkBalance();
                break;
            case 2:
                withdrawMoney();
                break;
            case 3:
                depositMoney();
                break;
            case 4:
                allTransactionHistory();
                break;
            case 5:
                std::cout << "Logging out...!\n";
                savetoFile();
                break;
            default:
                std::cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 5);
}

void ATM::checkATMCard() {
    std::string cardNumber;
    std::string pin;

    std::cout << "Enter ATM Card Number: ";
    std::getline(std::cin, cardNumber);

    std::cout << "Enter ATM Card Pin: ";
    std::getline(std::cin, pin);

    std::ifstream file(cardNumber + ".txt");
    if (file.is_open()) {
        std::getline(file, atmCardNumber);
        std::getline(file, accountNumber);
        std::getline(file, atmExpiryDate);
        std::getline(file, atmCVV);
        std::getline(file, atmPin);
        file.close();

        if (atmCardNumber == cardNumber && atmPin == pin) {
            std::cout << "Login Successful!\n";
            MainMenuATM();
        } else {
            std::cout << "Invalid ATM Card Number or Pin!\n";
        }
    } else {
        std::cout << "Card record not found! Make sure " << cardNumber << ".txt exists.\n";
    }
}

int main() {
    ATM atm;
    atm.checkATMCard();
    return 0;
}