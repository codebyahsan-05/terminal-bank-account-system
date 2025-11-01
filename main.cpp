#include <iostream>
#include <limits>
#include <string>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <cstdio>

class BankAccount {
private:
    std::string accountNumber;
    std::string accountHolderName;
    double balance;
    static const std::string filename;

    void clearInputBuffer() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    double getValidAmount(const std::string& prompt) {
        double amount;
        while (true) {
            std::cout << prompt;
            if (std::cin >> amount) {
                if (amount > 0) {
                    return amount;
                } else {
                    std::cout << "Amount must be greater than 0. Please try again.\n";
                }
            } else {
                std::cout << "Invalid input! Please enter a valid number.\n";
                clearInputBuffer();
            }
        }
    }

    std::string getStringInput(const std::string& prompt) {
        std::string input;
        std::cout << prompt;
        std::getline(std::cin, input);
        return input;
    }

    std::string generateAccountNumber() {
        static int accountCounter = 1000;
        return "ACC" + std::to_string(accountCounter++);
    }

    void saveToFile() const {
        std::ofstream file(filename, std::ios::app);
        if (file.is_open()) {
            file << accountNumber << "|" << accountHolderName << "|" << balance << "\n";
            file.close();
        }
    }

    static void updateFile(const std::string& accountNum, double newBalance) {
        std::ifstream inFile(filename);
        std::ofstream outFile("temp_" + filename);
        
        if (!inFile.is_open() || !outFile.is_open()) {
            return;
        }

        std::string line;
        while (std::getline(inFile, line)) {
            std::istringstream iss(line);
            std::string accNum, name;
            double bal;
            std::string segment;
            
            std::getline(iss, accNum, '|');
            std::getline(iss, name, '|');
            iss >> bal;
            
            if (accNum == accountNum) {
                outFile << accNum << "|" << name << "|" << newBalance << "\n";
            } else {
                outFile << line << "\n";
            }
        }
        
        inFile.close();
        outFile.close();
        
        std::remove(filename.c_str());
        std::rename(("temp_" + filename).c_str(), filename.c_str());
    }

    static BankAccount* loadFromFile(const std::string& accountNum) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            return nullptr;
        }

        std::string line;
        while (std::getline(file, line)) {
            std::istringstream iss(line);
            std::string accNum, name;
            double bal;
            std::string segment;
            
            std::getline(iss, accNum, '|');
            std::getline(iss, name, '|');
            iss >> bal;
            
            if (accNum == accountNum) {
                file.close();
                BankAccount* account = new BankAccount(accNum, name, bal);
                return account;
            }
        }
        
        file.close();
        return nullptr;
    }

public:
    BankAccount() : accountNumber(""), accountHolderName(""), balance(0.0) {}

    BankAccount(const std::string& accNum, const std::string& name, double bal)
        : accountNumber(accNum), accountHolderName(name), balance(bal) {}

    void createAccount() {
        std::cout << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "         Create New Account\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        
        accountNumber = generateAccountNumber();
        accountHolderName = getStringInput("Enter account holder name: ");
        
        std::cout << "Enter initial deposit amount: $";
        balance = getValidAmount("");
        clearInputBuffer();

        saveToFile();

        std::cout << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "  ✓ Account created successfully!\n";
        std::cout << "  Account Number: " << accountNumber << "\n";
        std::cout << "  Account Holder: " << accountHolderName << "\n";
        std::cout << "  Initial Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "\n";
    }

    bool loadAccount() {
        std::string accNum = getStringInput("Enter account number: ");
        
        BankAccount* loadedAccount = loadFromFile(accNum);
        if (loadedAccount) {
            accountNumber = loadedAccount->accountNumber;
            accountHolderName = loadedAccount->accountHolderName;
            balance = loadedAccount->balance;
            delete loadedAccount;
            return true;
        } else {
            std::cout << "\n";
            std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
            std::cout << "  ✗ Account not found!\n";
            std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
            std::cout << "\n";
            return false;
        }
    }

    void deposit() {
        if (accountNumber.empty()) {
            std::cout << "\nPlease create or load an account first!\n\n";
            return;
        }

        double amount = getValidAmount("Enter amount to deposit: $");
        clearInputBuffer();

        balance += amount;
        updateFile(accountNumber, balance);

        std::cout << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "  ✓ $" << std::fixed << std::setprecision(2) << amount 
                  << " deposited successfully!\n";
        std::cout << "  New Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "\n";
    }

    void withdraw() {
        if (accountNumber.empty()) {
            std::cout << "\nPlease create or load an account first!\n\n";
            return;
        }

        double amount = getValidAmount("Enter amount to withdraw: $");
        clearInputBuffer();

        if (amount > balance) {
            std::cout << "\n";
            std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
            std::cout << "  ✗ Insufficient balance!\n";
            std::cout << "  Available Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
            std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
            std::cout << "\n";
            return;
        }

        balance -= amount;
        updateFile(accountNumber, balance);

        std::cout << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "  ✓ $" << std::fixed << std::setprecision(2) << amount 
                  << " withdrawn successfully!\n";
        std::cout << "  Remaining Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "\n";
    }

    void showBalance() const {
        if (accountNumber.empty()) {
            std::cout << "\nPlease create or load an account first!\n\n";
            return;
        }

        std::cout << "\n";
        std::cout << "╔═══════════════════════════════════════╗\n";
        std::cout << "║         Account Information          ║\n";
        std::cout << "╚═══════════════════════════════════════╝\n";
        std::cout << "\n";
        std::cout << "  Account Number: " << accountNumber << "\n";
        std::cout << "  Account Holder: " << accountHolderName << "\n";
        std::cout << "  Current Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
        std::cout << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "\n";
    }

    bool hasAccount() const {
        return !accountNumber.empty();
    }

    static void displayMenu() {
        std::cout << "\n";
        std::cout << "╔═══════════════════════════════════════╗\n";
        std::cout << "║      Bank Account System Menu        ║\n";
        std::cout << "╚═══════════════════════════════════════╝\n";
        std::cout << "\n";
        std::cout << "Select an option:\n\n";
        std::cout << "  1. Create Account\n";
        std::cout << "  2. Load Account\n";
        std::cout << "  3. Deposit Money\n";
        std::cout << "  4. Withdraw Money\n";
        std::cout << "  5. Show Balance\n";
        std::cout << "  6. Exit\n";
        std::cout << "\n";
        std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
        std::cout << "Enter your choice (1-6): ";
    }

    static int getMenuChoice() {
        int choice;
        while (true) {
            displayMenu();
            if (std::cin >> choice) {
                if (choice >= 1 && choice <= 6) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    return choice;
                } else {
                    std::cout << "Invalid choice! Please enter a number between 1 and 6.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            } else {
                std::cout << "Invalid input! Please enter a valid number.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }

    void run() {
        while (true) {
            int choice = getMenuChoice();

            switch (choice) {
                case 1:
                    std::cout << "\n✓ Selected: Create Account\n";
                    createAccount();
                    break;
                
                case 2:
                    std::cout << "\n✓ Selected: Load Account\n";
                    if (loadAccount()) {
                        std::cout << "✓ Account loaded successfully!\n";
                        showBalance();
                    }
                    break;
                
                case 3:
                    std::cout << "\n✓ Selected: Deposit Money\n";
                    deposit();
                    break;
                
                case 4:
                    std::cout << "\n✓ Selected: Withdraw Money\n";
                    withdraw();
                    break;
                
                case 5:
                    std::cout << "\n✓ Selected: Show Balance\n";
                    showBalance();
                    break;
                
                case 6:
                    std::cout << "\n";
                    std::cout << "╔═══════════════════════════════════════╗\n";
                    std::cout << "║   Thank you for using Bank System!    ║\n";
                    std::cout << "╚═══════════════════════════════════════╝\n";
                    std::cout << "\n";
                    return;
                
                default:
                    std::cout << "Invalid choice! Please try again.\n";
                    break;
            }
        }
    }
};

const std::string BankAccount::filename = "accounts.txt";

int main() {
    std::cout << "\n";
    std::cout << "╔═══════════════════════════════════════╗\n";
    std::cout << "║    Welcome to Bank Account System!    ║\n";
    std::cout << "╚═══════════════════════════════════════╝\n";
    
    BankAccount bankSystem;
    bankSystem.run();
    
    return 0;
}

