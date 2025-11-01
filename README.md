# 🏦 Bank Account System

A console-based bank account management system written in C++. Create accounts, deposit and withdraw money, and view balances with persistent file storage!

## 📖 Description

This is a bank account management system that allows you to create accounts, perform deposits and withdrawals, and check balances. The application uses file handling to persist account data between sessions, demonstrating class-based design and file I/O operations in C++.

## ✨ Features

- **➕ Create Account**: Create new bank accounts with account numbers and initial deposits
- **💾 Load Account**: Load existing accounts from file storage
- **💰 Deposit Money**: Add funds to your account
- **💸 Withdraw Money**: Remove funds from your account (with balance validation)
- **📊 Show Balance**: Display account information and current balance
- **💾 File Handling**: Persistent storage using text files
- **📋 Menu-Driven Interface**: Easy-to-use menu system with switch statements
- **🔒 Input Validation**: Robust error handling for invalid inputs
- **⚙️ Professional Code Quality**: Object-oriented design with clean class structure

## 🛠️ Requirements

- **Compiler**: GCC (g++) 7.0+ or Clang 5.0+ with C++17 support
- **OS**: Windows, Linux, or macOS

## 📦 Building

### Windows
```bash
build-static.bat
```

### Linux/macOS
```bash
chmod +x build-static.sh
./build-static.sh
```

### Manual Build
```bash
g++ -std=c++17 -Wall -Wextra -pedantic -O3 -o bank-account-system main.cpp
```

## 🚀 Running

### Windows
```bash
bank-account-system-static.exe
```

### Linux/macOS
```bash
./bank-account-system-static
```

## 💡 Usage

1. Run the executable
2. Select an option from the menu:
   - **1. Create Account**: Create a new bank account with name and initial deposit
   - **2. Load Account**: Load an existing account by account number
   - **3. Deposit Money**: Add money to the current account
   - **4. Withdraw Money**: Remove money from the current account
   - **5. Show Balance**: Display account details and balance
   - **6. Exit**: Close the application
3. Account data is automatically saved to `accounts.txt` file

## 📝 Example

```
╔═══════════════════════════════════════╗
║    Welcome to Bank Account System!    ║
╚═══════════════════════════════════════╝

╔═══════════════════════════════════════╗
║      Bank Account System Menu        ║
╚═══════════════════════════════════════╝

Select an option:

  1. Create Account
  2. Load Account
  3. Deposit Money
  4. Withdraw Money
  5. Show Balance
  6. Exit

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
Enter your choice (1-6): 1

✓ Selected: Create Account

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
         Create New Account
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
Enter account holder name: John Doe
Enter initial deposit amount: $1000.00

━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
  ✓ Account created successfully!
  Account Number: ACC1000
  Account Holder: John Doe
  Initial Balance: $1000.00
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
```

## 🔧 Technical Details

- Uses C++17 standard
- Object-oriented design with `BankAccount` class
- File handling using `std::fstream` for persistent storage
- Switch statements for menu navigation
- Input validation and error handling
- Account data stored in `accounts.txt` (pipe-delimited format)
- Cross-platform compatible

## 📄 File Format

Account data is stored in `accounts.txt` in the format:
```
ACCOUNT_NUMBER|ACCOUNT_HOLDER_NAME|BALANCE
```

Example:
```
ACC1000|John Doe|1000.00
ACC1001|Jane Smith|2500.50
```

## 📄 License

This project is open source and available for educational purposes.

