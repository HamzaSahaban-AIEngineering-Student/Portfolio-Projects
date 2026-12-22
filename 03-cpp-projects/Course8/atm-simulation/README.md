# ATM Simulation

A C++ command-line application that simulates the customer side of an ATM. Customers sign in with an account number and PIN, then use a menu to withdraw funds, make deposits, and check their balance.

## Features

| Operation | What it does |
| --- | --- |
| Account sign-in | Checks the account number and PIN before opening the ATM menu |
| Quick withdrawal | Lets the customer pick from preset withdrawal amounts |
| Custom withdrawal | Lets the customer enter a withdrawal amount and rejects requests above the available balance |
| Deposit | Adds funds to the customer's account |
| Balance inquiry | Displays the current account balance |

The application saves updated balances to a local text file so they persist between sessions. Use fictional accounts and PINs when running the simulation.

## Build and run

Requires a C++ compiler and CMake. Run these commands from this folder on macOS or Linux:

```bash
cmake -S . -B build
cmake --build build
./build/atm_simulation
```

## Suggested demo

1. Sign in with a fictional account and check its starting balance.
2. Make a quick withdrawal and verify the new balance.
3. Try a custom withdrawal above the available balance and confirm that the balance stays the same.
4. Make a deposit, exit, and sign in again to verify that the updated balance was saved.

## Related project

The [Banking System Simulation](../Bank_System_Update_Adding_permissions) covers the staff side of banking, including client records, transactions, and staff permissions.

Built for Course 8 of Mohammed Abu-Hadhoud's Programming Advices roadmap.
