#include <iostream>
#include <string>

using namespace std;

// Transaction record structure
struct Transaction {
    string type;        // "Deposit", "Withdrawal", "Interest", "Fee"
    double amount;
    double balanceAfter;
    string timestamp;
    string description;
    
    // Default constructor
    Transaction() : type(""), amount(0), balanceAfter(0), timestamp(""), description("") {}
    
    Transaction(const string& t, double amt, double bal, const string& desc = "")
        : type(t), amount(amt), balanceAfter(bal), description(desc) {
        // Get current timestamp
        time_t now = time(0);
        timestamp = ctime(&now);
        timestamp.pop_back(); // Remove newline character
    }
};

class BankAccount {
private:
    string accountNumber;
    string accountHolderName;
    double balance;
    string accountType;
    Transaction transactionHistory[100];  // Fixed array for transactions
    int transactionCount;
    double interestRate;
    
    // Private helper methods
    bool isValidAmount(double amount) const {
        return amount > 0 && amount <= 1000000; // Max single transaction limit
    }
    
    bool hasSufficientFunds(double amount) const {
        return balance >= amount;
    }
    
    void logTransaction(const string& type, double amount, const string& description = "") {
        if (transactionCount < 100) {
            transactionHistory[transactionCount] = Transaction(type, amount, balance, description);
            transactionCount++;
        }
    }
    
    string generateAccountNumber() {
        // Simple account number generation (in real system, this would be more sophisticated)
        static int accountCounter = 1000;
        return "ACC" + to_string(++accountCounter);
    }

public:
    // Constructor with initialization
    BankAccount(const string& holderName, const string& type = "Savings", double initialDeposit = 0.0)
        : accountHolderName(holderName), accountType(type), balance(0.0), 
          interestRate(2.5), transactionCount(0) {
        
        // Validate initial deposit
        if (initialDeposit < 0) {
            cout << "Warning: Initial deposit cannot be negative. Setting to 0." << endl;
            initialDeposit = 0.0;
        }
        
        accountNumber = generateAccountNumber();
        balance = initialDeposit;
        
        cout << "Bank Account created successfully!" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Account Type: " << accountType << endl;
        cout << "Initial Balance: $" << balance << endl;
        
        // Log initial deposit if any
        if (initialDeposit > 0) {
            logTransaction("Initial Deposit", initialDeposit, "Account opening deposit");
        }
    }
    
    // Destructor
    ~BankAccount() {
        cout << "Bank Account " << accountNumber << " closed." << endl;
    }
    
    // Deposit method
    bool deposit(double amount) {
        if (!isValidAmount(amount)) {
            cout << "Error: Invalid deposit amount. Amount must be between $0.01 and $1,000,000." << endl;
            return false;
        }
        
        balance += amount;
        logTransaction("Deposit", amount, "Cash deposit");
        
        cout << "Deposit successful!" << endl;
        cout << "Amount deposited: $" << amount << endl;
        cout << "New balance: $" << balance << endl;
        
        return true;
    }
    
    // Withdraw method
    bool withdraw(double amount) {
        if (!isValidAmount(amount)) {
            cout << "Error: Invalid withdrawal amount. Amount must be between $0.01 and $1,000,000." << endl;
            return false;
        }
        
        if (!hasSufficientFunds(amount)) {
            cout << "Error: Insufficient funds!" << endl;
            cout << "Requested: $" << amount << endl;
            cout << "Available: $" << balance << endl;
            return false;
        }
        
        balance -= amount;
        logTransaction("Withdrawal", -amount, "Cash withdrawal");
        
        cout << "Withdrawal successful!" << endl;
        cout << "Amount withdrawn: $" << amount << endl;
        cout << "Remaining balance: $" << balance << endl;
        
        return true;
    }
    
    // Display account information
    void display() const {
        cout << "\n=== Bank Account Information ===" << endl;
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Account Type: " << accountType << endl;
        cout << "Current Balance: $" << balance << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
        cout << "Total Transactions: " << transactionCount << endl;
    }
    
    // Display transaction history
    void displayTransactionHistory() const {
        cout << "\n=== Transaction History ===" << endl;
        if (transactionCount == 0) {
            cout << "No transactions recorded." << endl;
            return;
        }
        
        cout << "Type\t\tAmount\t\tBalance After\tTimestamp\t\tDescription" << endl;
        cout << string(80, '-') << endl;
        
        for (int i = 0; i < transactionCount; i++) {
            cout << transactionHistory[i].type << "\t\t" << transactionHistory[i].amount << "\t\t" 
                 << transactionHistory[i].balanceAfter << "\t\t" << transactionHistory[i].timestamp << "\t" 
                 << transactionHistory[i].description << endl;
        }
    }
    
    // Calculate and add interest
    void addInterest() {
        if (balance > 0) {
            double interest = balance * (interestRate / 100.0);
            balance += interest;
            logTransaction("Interest", interest, "Monthly interest credit");
            
        cout << "Interest added: $" << interest << endl;
        cout << "New balance: $" << balance << endl;
        }
    }
    
    // Transfer money to another account
    bool transfer(BankAccount& recipient, double amount) {
        if (!isValidAmount(amount)) {
            cout << "Error: Invalid transfer amount." << endl;
            return false;
        }
        
        if (!hasSufficientFunds(amount)) {
            cout << "Error: Insufficient funds for transfer." << endl;
            return false;
        }
        
        // Withdraw from this account
        balance -= amount;
        logTransaction("Transfer Out", -amount, "Transfer to " + recipient.accountNumber);
        
        // Deposit to recipient account
        recipient.balance += amount;
        recipient.logTransaction("Transfer In", amount, "Transfer from " + accountNumber);
        
        cout << "Transfer successful!" << endl;
        cout << "Amount transferred: $" << amount << endl;
        cout << "From: " << accountNumber << " (Balance: $" << balance << ")" << endl;
        cout << "To: " << recipient.accountNumber << " (Balance: $" << recipient.balance << ")" << endl;
        
        return true;
    }
    
    // Getters (controlled access to private data)
    string getAccountNumber() const { return accountNumber; }
    string getAccountHolderName() const { return accountHolderName; }
    double getBalance() const { return balance; }
    string getAccountType() const { return accountType; }
    double getInterestRate() const { return interestRate; }
    int getTransactionCount() const { return transactionCount; }
    
    // Setters with validation
    bool setInterestRate(double newRate) {
        if (newRate >= 0 && newRate <= 20) { // Reasonable interest rate range
            interestRate = newRate;
            cout << "Interest rate updated to " << interestRate << "%" << endl;
            return true;
        } else {
            cout << "Error: Invalid interest rate. Must be between 0% and 20%." << endl;
            return false;
        }
    }
    
    bool setAccountType(const string& newType) {
        if (newType == "Savings" || newType == "Checking" || newType == "Business") {
            accountType = newType;
            cout << "Account type updated to " << accountType << endl;
            return true;
        } else {
            cout << "Error: Invalid account type. Must be Savings, Checking, or Business." << endl;
            return false;
        }
    }
    
    // Method to demonstrate encapsulation violation attempt
    void demonstrateEncapsulation() {
        cout << "\n=== Encapsulation Demonstration ===" << endl;
        cout << "Attempting to access private members directly:" << endl;
        cout << "❌ balance = 1000000;  // This would be illegal - compilation error!" << endl;
        cout << "❌ accountNumber = \"FAKE123\";  // This would be illegal - compilation error!" << endl;
        
        cout << "\nProper way to access/modify data:" << endl;
        cout << "✅ getBalance() returns: $" << getBalance() << endl;
        cout << "✅ deposit(1000) - goes through validation" << endl;
        cout << "✅ withdraw(500) - goes through validation" << endl;
    }
};

int main() {
    cout << "=== Q9: BankAccount Class Demonstration ===" << endl;
    
    cout << "\n--- Creating Bank Accounts ---" << endl;
    BankAccount account1("John Doe", "Savings", 1000.0);
    BankAccount account2("Jane Smith", "Checking", 500.0);
    
    cout << "\n--- Account Operations ---" << endl;
    account1.display();
    
    cout << "\n--- Deposits ---" << endl;
    account1.deposit(500.0);
    account1.deposit(250.75);
    
    cout << "\n--- Withdrawals ---" << endl;
    account1.withdraw(200.0);
    account1.withdraw(1500.0); // This should fail - insufficient funds
    
    cout << "\n--- Transfer ---" << endl;
    account1.transfer(account2, 300.0);
    
    cout << "\n--- Interest ---" << endl;
    account1.addInterest();
    
    cout << "\n--- Final Account Status ---" << endl;
    account1.display();
    account2.display();
    
    cout << "\n--- Transaction History ---" << endl;
    account1.displayTransactionHistory();
    
    cout << "\n--- Account Settings ---" << endl;
    account1.setInterestRate(3.0);
    account1.setAccountType("Business");
    account1.display();
    
    cout << "\n--- Testing Invalid Operations ---" << endl;
    account1.deposit(-100);      // Invalid amount
    account1.withdraw(0);       // Invalid amount
    account1.withdraw(10000000); // Amount too large
    account1.setInterestRate(25); // Invalid interest rate
    account1.setAccountType("Invalid"); // Invalid account type
    
    cout << "\n--- Encapsulation Demonstration ---" << endl;
    account1.demonstrateEncapsulation();
    
    cout << "\n--- Multiple Account Operations ---" << endl;
    BankAccount account3("Bob Johnson", "Savings", 2000.0);
    
    cout << "\nTransferring between multiple accounts:" << endl;
    account3.transfer(account1, 500.0);
    account1.transfer(account2, 200.0);
    
    cout << "\nFinal balances:" << endl;
    account1.display();
    account2.display();
    account3.display();
    
    cout << "\n=== Explanation ===" << endl;
    cout << "Data hiding is essential in banking systems because:" << endl;
    cout << "1. Security: Private members prevent unauthorized access to sensitive data" << endl;
    cout << "2. Integrity: Balance and account details cannot be modified directly" << endl;
    cout << "3. Validation: All operations go through validated methods with error checking" << endl;
    cout << "4. Audit Trail: All transactions are logged and traceable" << endl;
    cout << "5. Compliance: Meets banking regulations and security standards" << endl;
    cout << "6. Error Prevention: Prevents invalid operations that could corrupt account data" << endl;
    cout << "7. Business Logic: Ensures banking rules are enforced (e.g., minimum balance)" << endl;
    cout << "8. Fraud Prevention: Makes it difficult for malicious code to manipulate accounts" << endl;
    
    cout << "\nBenefits of encapsulation in banking:" << endl;
    cout << "- Controlled access through getters and setters" << endl;
    cout << "- Input validation prevents invalid transactions" << endl;
    cout << "- Transaction logging for audit purposes" << endl;
    cout << "- Consistent interface for all account operations" << endl;
    cout << "- Protection against data corruption and unauthorized access" << endl;
    
    return 0;
}
