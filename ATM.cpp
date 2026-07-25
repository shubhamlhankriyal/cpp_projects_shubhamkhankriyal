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
    void createNewCard(const std::string& cardNumber);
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

void ATM::createNewCard(const std::string& cardNumber) {
    std::cout << "\n--- Card Not Found. Let's Create a New Account ---\n";
    
    atmCardNumber = cardNumber;
    
    std::cout << "Enter new Account Number (e.g., ACC123): ";
    std::getline(std::cin, accountNumber);

    std::cout << "Enter Expiry Date (MM/YY): ";
    std::getline(std::cin, atmExpiryDate);

    std::cout << "Enter CVV: ";
    std::getline(std::cin, atmCVV);

    std::cout << "Set a 4-digit PIN: ";
    std::getline(std::cin, atmPin);

    // Save the card details file (e.g., 12345.txt)
    std::ofstream cardFile(atmCardNumber + ".txt");
    if (cardFile.is_open()) {
        cardFile << atmCardNumber << "\n";
        cardFile << accountNumber << "\n";
        cardFile << atmExpiryDate << "\n";
        cardFile << atmCVV << "\n";
        cardFile << atmPin << "\n";
        cardFile.close();
    }

    // Initialize blank data file for the account (e.g., ACC123_data.txt with $0.0 balance)
    balance = 0.0;
    savetoFile();

    std::cout << "Account and ATM Card created successfully! Logging you in...\n";
    MainMenuATM();
}

void ATM::checkATMCard() {
    std::string cardNumber;
    std::string pin;

    std::cout << "Enter ATM Card Number: ";
    std::getline(std::cin, cardNumber);

    // Try to open the card file
    std::ifstream file(cardNumber + ".txt");
    if (file.is_open()) {
        std::getline(file, atmCardNumber);
        std::getline(file, accountNumber);
        std::getline(file, atmExpiryDate);
        std::getline(file, atmCVV);
        std::getline(file, atmPin);
        file.close();

        std::cout << "Enter ATM Card Pin: ";
        std::getline(std::cin, pin);

        if (atmPin == pin) {
            std::cout << "Login Successful!\n";
            MainMenuATM();
        } else {
            std::cout << "Invalid PIN!\n";
        }
    } else {
        // If the card file does not exist, automatically trigger creation!
        char choice;
        std::cout << "Card number does not exist. Do you want to create a new card with this number? (y/n): ";
        std::cin >> choice;
        std::cin.ignore();

        if (choice == 'y' || choice == 'Y') {
            createNewCard(cardNumber);
        } else {
            std::cout << "Exiting...\n";
        }
    }
}

int main() {
    ATM atm;
    atm.checkATMCard();
    return 0;
}