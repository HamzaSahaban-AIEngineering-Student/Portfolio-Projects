# Banking System Simulation

A menu-driven C++ console application built for Course 7. This repository includes the original client management application and an extended version with banking transactions, so you can compare the two implementations side by side.

## Project versions

### [Part 1 — Client Management](part-1-client-management/)

- List, add, find, update, and delete client records by account number.
- Check for duplicate account numbers before adding a client.
- Save records to a local text file so changes persist across runs.

### [Part 2 — Adding Banking Transactions](part-2-transactions/)

I extended Part 1 by reusing the existing client records, account lookup, and file storage. I added a separate transactions menu with three features:

- **Deposit** adds money to an existing account.
- **Withdraw** checks that the requested amount fits within the available balance before subtracting it.
- **Total Balance** displays each client's balance and calculates the total across all accounts.

## Run locally

You need a C++17 compiler on macOS or Linux. Run either set of commands from the `banking-system-simulation` folder.

### Run Part 1

```bash
cd part-1-client-management
[ -f Clients.txt ] || cp ../Clients.example.txt Clients.txt
c++ -std=c++17 main.cpp -o banking-sim
./banking-sim
```

### Run Part 2

```bash
cd part-2-transactions
mkdir -p build src
[ -f src/Clients.txt ] || cp ../Clients.example.txt src/Clients.txt
c++ -std=c++17 main.cpp -o build/banking-sim
cd build
./banking-sim
```

From the main menu, choose **6 — Transactions**, then **3 — Total Balance** to see the balance report.

### Run in CLion

Open the folder for the version you want to run as a CMake project. Use the sample data setup above and set the working directory in the run configuration:

| Version | Working directory | Data file |
| --- | --- | --- |
| Part 1 | `part-1-client-management/` | `Clients.txt` |
| Part 2 | `part-2-transactions/build/` | `../src/Clients.txt` |

`Clients.example.txt` contains fictional records. The application stores demo PINs in plain text, so use fictional data only.
