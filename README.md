# SACCO Savings Ledger

A small C++ console program that records deposits and withdrawals for SACCO (Savings and Credit Cooperative) accounts and works out each account's balance from its transactions.

> **Status:** A simple learning project. Data is kept in memory only, so it is lost when the program closes.

## Screenshots

| Deposits | Withdrawals |
|---|---|
| ![Deposits](screenshots/deposit.jpg) | ![Withdrawals and History](screenshots/history_and_withdraw.jpg) |

| Validation and exit |
|---|
| ![History](screenshots/validate.jpg) |![Exit](screenshots/exit.jpg)

## Features

- Deposit money into an account (account number, farmer ID, amount)
- Withdraw money, refused if the balance is too low or the account does not exist
- View an account's balance, calculated from all of its deposits and withdrawals
- View an account's transaction history with timestamps
- Input validation: letters, zero, negative and oversized numbers are rejected and asked for again
- One farmer ID per account: a deposit under a different farmer ID is refused
- Amounts are stored as whole shillings (`long long`) to avoid floating-point rounding errors

## Example session

```
1. Deposit
2. Withdraw
3. View balance
4. View history
5. Exit
Choose an option (1-5): 1
Account number: 101
Farmer ID: 5
Deposit amount (UGX): 50000
Deposited UGX 50,000 at 2026-12-14 06:33:20.
New balance: UGX 50,000

Choose an option (1-5): 2
Account number: 101
Withdrawal amount (UGX): 90000
Not enough funds. Balance is UGX 50,000.
```

## Build and run

You need a C++ compiler (g++ from MinGW, or the one bundled with Code::Blocks).

**Command line:**

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o sacco
./sacco
```

On Windows PowerShell, run it with `.\sacco.exe`.

**Code::Blocks:** open `sacco.cbp` and press **F9** (Build and run).

## How it works

- `Transaction` holds one deposit or withdrawal: account number, farmer ID, amount (positive for deposits, negative for withdrawals) and a timestamp.
- `Ledger` keeps a list of transactions. A balance is the sum of that account's transactions, so the history and the balance can never disagree.
- Small helper functions handle input checking, money formatting and time formatting.

## Limitations and ideas

- [ ] Save and load transactions from a file so data survives restarts
- [ ] Member registration with names and contact details
- [ ] Loans with interest calculations and repayment schedules
- [ ] Unit tests for the ledger

## Author

**Najati Nabukenya**, Computer Engineering student, ISBAT University
[LinkedIn](https://linkedin.com/in/nabukenya-najati-b64737334/) · [GitHub](https://github.com/Nelja-creator)