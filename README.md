# ATM-System

This project is a console-based ATM system developed using C++.  
It simulates the basic working of an ATM machine and allows users to perform common banking operations.

## What the project does
- User login using account number and PIN
- Balance enquiry
- Cash withdrawal and deposit
- Money transfer between accounts
- Change PIN and mobile number
- Transaction history with timestamps
- Account lock after multiple wrong PIN attempts
- Data is saved and loaded automatically using files

## Main concept / data structure used
This project is mainly based on **Object-Oriented Programming (OOP)**.

I used:
- Classes and objects to represent users and the ATM system
- Encapsulation to keep user data secure
- Vectors to store multiple users and transaction history
- File handling to store data permanently (`users.dat`)

## Why OOP was used
An ATM system naturally fits OOP because:
- Each user can be treated as an object
- Operations like withdraw, deposit, and transfer belong to that object
- It makes the code modular, readable, and easy to expand

## How to run
```
g++ ATMSystem.cpp -o atm.exe
.\atm.exe
```
