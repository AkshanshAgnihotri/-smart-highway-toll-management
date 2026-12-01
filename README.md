# Highway Toll & Traffic Violation Management System

A console-based highway management simulation developed using C++17 and Object-Oriented Programming.

## Features

- Vehicle registration and duplicate registration prevention
- Automatic toll calculation by vehicle category
- Vehicle entry and exit tracking
- Speed violation detection and fine calculation
- Vehicle search
- Revenue and transaction reports
- File handling for persistent records

## Tech Stack

- C++17
- OOP and Encapsulation
- STL (Vector, Unordered Set)
- File Handling

## Vehicle Toll Rates (Demo)

| Vehicle | Toll |
|---|---:|
| Bike | Rs. 20 |
| Car | Rs. 50 |
| Bus | Rs. 100 |
| Truck | Rs. 150 |

These are illustrative project rates, not official highway rates.

## Run Locally

Compile:

```bash
g++ -std=c++17 -Wall -Wextra main.cpp -o highway.exe
```

Run on Windows PowerShell:

```powershell
.\highway.exe
```

## Data Storage

Vehicle details are stored in `vehicles.txt` and transaction records in `transactions.txt`.

These runtime data files are excluded from Git.

## Purpose

An educational project demonstrating OOP, data management, file handling, and basic highway toll and traffic management logic.
