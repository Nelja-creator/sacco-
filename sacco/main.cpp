// SACCO savings ledger - a small console program.
// Records deposits and withdrawals per account and works out balances from them.
// Amounts are whole Uganda shillings (UGX), stored as long long to avoid
// floating-point rounding errors.

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

// ---------- Data ----------

struct Transaction {
    int accountNumber;
    int farmerId;
    long long amount;   // positive = deposit, negative = withdrawal (UGX)
    time_t timestamp;
};

class Ledger {
public:
    // Finds the farmer ID that owns an account. Returns false if the account has no history yet.
    bool findFarmerId(int account, int& farmerId) const {
        for (const Transaction& t : entries) {
            if (t.accountNumber == account) {
                farmerId = t.farmerId;
                return true;
            }
        }
        return false;
    }

    // The balance is the sum of every deposit and withdrawal on the account.
    long long balance(int account) const {
        long long total = 0;
        for (const Transaction& t : entries) {
            if (t.accountNumber == account) {
                total += t.amount;
            }
        }
        return total;
    }

    // Returns false if the account already belongs to a different farmer.
    bool deposit(int account, int farmerId, long long amount) {
        int owner;
        if (findFarmerId(account, owner) && owner != farmerId) {
            return false;
        }
        entries.push_back({account, farmerId, amount, time(nullptr)});
        return true;
    }

    // Returns false if the account does not exist or the balance is too low.
    bool withdraw(int account, long long amount) {
        int owner;
        if (!findFarmerId(account, owner) || balance(account) < amount) {
            return false;
        }
        entries.push_back({account, owner, -amount, time(nullptr)});
        return true;
    }

    const vector<Transaction>& all() const { return entries; }

private:
    vector<Transaction> entries;
};

// ---------- Helpers ----------

string formatTime(time_t t) {
    char buffer[32];
    tm* info = localtime(&t);
    if (info == nullptr) {
        return "unknown time";
    }
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", info);
    return buffer;
}

// 1234567 -> "UGX 1,234,567"
string formatMoney(long long value) {
    string digits = to_string(value < 0 ? -value : value);
    string result;
    int count = 0;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
        result.insert(result.begin(), digits[i]);
        if (++count % 3 == 0 && i > 0) {
            result.insert(result.begin(), ',');
        }
    }
    return string("UGX ") + (value < 0 ? "-" : "") + result;
}

string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// Keeps asking until the user types a whole number between min and max.
long long readNumber(const string& prompt, long long min, long long max) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            cout << "\nInput closed. Exiting.\n";
            exit(0);
        }
        line = trim(line);
        try {
            size_t used = 0;
            long long value = stoll(line, &used);
            if (used == line.size() && value >= min && value <= max) {
                return value;
            }
        } catch (const exception&) {
            // not a number, fall through to the message below
        }
        cout << "Please enter a whole number between " << min << " and " << max << ".\n";
    }
}

const long long MAX_ID = 999999;
const long long MAX_AMOUNT = 1000000000000LL;  // 1 trillion UGX per transaction

// ---------- Menu actions ----------

void handleDeposit(Ledger& ledger) {
    int account = static_cast<int>(readNumber("Account number: ", 1, MAX_ID));
    int farmerId = static_cast<int>(readNumber("Farmer ID: ", 1, MAX_ID));
    long long amount = readNumber("Deposit amount (UGX): ", 1, MAX_AMOUNT);

    if (!ledger.deposit(account, farmerId, amount)) {
        int owner = 0;
        ledger.findFarmerId(account, owner);
        cout << "Account " << account << " belongs to farmer " << owner
             << ". Deposit not recorded.\n";
        return;
    }
    cout << "Deposited " << formatMoney(amount) << " at " << formatTime(time(nullptr)) << ".\n";
    cout << "New balance: " << formatMoney(ledger.balance(account)) << "\n";
}

void handleWithdraw(Ledger& ledger) {
    int account = static_cast<int>(readNumber("Account number: ", 1, MAX_ID));
    int owner;
    if (!ledger.findFarmerId(account, owner)) {
        cout << "Account " << account << " has no deposits yet.\n";
        return;
    }
    long long amount = readNumber("Withdrawal amount (UGX): ", 1, MAX_AMOUNT);

    if (!ledger.withdraw(account, amount)) {
        cout << "Not enough funds. Balance is " << formatMoney(ledger.balance(account)) << ".\n";
        return;
    }
    cout << "Withdrew " << formatMoney(amount) << " at " << formatTime(time(nullptr)) << ".\n";
    cout << "New balance: " << formatMoney(ledger.balance(account)) << "\n";
}

void handleBalance(const Ledger& ledger) {
    int account = static_cast<int>(readNumber("Account number: ", 1, MAX_ID));
    int owner;
    if (!ledger.findFarmerId(account, owner)) {
        cout << "Account " << account << " has no deposits yet.\n";
        return;
    }
    cout << "Account " << account << " (farmer " << owner << ")\n";
    cout << "Balance: " << formatMoney(ledger.balance(account)) << "\n";
}

void handleHistory(const Ledger& ledger) {
    int account = static_cast<int>(readNumber("Account number: ", 1, MAX_ID));
    bool found = false;
    for (const Transaction& t : ledger.all()) {
        if (t.accountNumber != account) {
            continue;
        }
        found = true;
        cout << formatTime(t.timestamp) << "  "
             << (t.amount >= 0 ? "Deposit   " : "Withdrawal") << "  "
             << formatMoney(t.amount) << "\n";
    }
    if (!found) {
        cout << "Account " << account << " has no transactions yet.\n";
    }
}

// ---------- Main ----------

int main() {
    Ledger ledger;
    cout << "Welcome to the SACCO savings ledger.\n";

    bool running = true;
    while (running) {
        cout << "\n----------------------------------------\n";
        cout << "1. Deposit\n2. Withdraw\n3. View balance\n4. View history\n5. Exit\n";
        switch (static_cast<int>(readNumber("Choose an option (1-5): ", 1, 5))) {
            case 1: handleDeposit(ledger); break;
            case 2: handleWithdraw(ledger); break;
            case 3: handleBalance(ledger); break;
            case 4: handleHistory(ledger); break;
            case 5: running = false; cout << "Goodbye.\n"; break;
        }
    }
    return 0;
}