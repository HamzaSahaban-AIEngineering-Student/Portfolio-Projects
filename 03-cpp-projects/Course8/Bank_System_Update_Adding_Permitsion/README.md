# Banking System Simulation — User Management & Permissions

A C++ command-line application that simulates day-to-day bank operations. It extends the [original Banking System Simulation](../../Course7/banking-system-simulation) with staff sign-in, user account management, and permissions that control which operations each staff member can perform.

## Features

| Area | Operations |
| --- | --- |
| Client records | List, find, add, update, and delete client accounts |
| Transactions | Deposit funds, withdraw funds, and report the total balance across client accounts |
| Staff accounts | List, find, add, update, and delete staff users |
| Permissions | Grant access to individual operations or full access to the system |

## How permissions work

The application checks the signed-in user's permissions before opening a restricted operation. For example, a staff member can be granted access to look up clients without receiving permission to delete their records or manage staff accounts.

Client and staff records are stored in local text files so changes persist between sessions. Use fictional records and credentials when running the simulation.

## Build and run

Requires a C++ compiler and CMake. Run these commands from this folder on macOS or Linux:

```bash
cmake -S . -B build
cmake --build build
./build/bank_system_update
```

## Suggested demo

1. Sign in with a staff account that can manage users.
2. Create a staff user with permission to find clients only.
3. Sign in as that user and look up a client.
4. Try to open the transactions menu to demonstrate how the application handles a restricted operation.

## Course context

Built for Course 8 of Mohammed Abu-Hadhoud's Programming Advices roadmap.
