# Banking System Simulation

A menu-driven C++ console application for managing simulated bank client records. I built it as my Course 7 project to apply C++ fundamentals from earlier courses in one program.

- List, add, find, update, and delete client records by account number.
- Check for duplicate account numbers before adding clients.
- Store records in a local text file so changes persist across runs.
- Use structs, vectors, enums, string parsing, and file streams to organize the program and its data.

## Run locally

From this folder, use a C++17 compiler and run the following commands on macOS or Linux.

```bash
[ -f Clients.txt ] || cp Clients.example.txt Clients.txt
c++ -std=c++17 main.cpp -o banking-sim
./banking-sim
```

In CLion, open this folder as a CMake project and select the `banking-sim` target. Set the run configuration's working directory to this folder so the program can find `Clients.txt`.

`Clients.example.txt` contains fictional records. The application stores demo PINs in plain text, so use fictional data only.
