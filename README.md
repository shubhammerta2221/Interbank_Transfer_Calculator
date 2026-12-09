# 🏦 Interbank Transfer Charge Calculator (P322)

## 📌 Project Overview

The **Interbank Transfer Charge Calculator** is a console-based banking application developed using C++.

This project calculates transaction charges for three types of bank transfers:

1. NEFT (National Electronic Funds Transfer)
2. RTGS (Real Time Gross Settlement)
3. IMPS (Immediate Payment Service)

The application calculates transfer fees, GST and total charges. It also generates short and detailed transaction receipts.

This project demonstrates important Object-Oriented Programming (OOP) concepts such as inheritance, virtual functions, function overriding, constant members, constructors, function overloading and runtime polymorphism.

---

## 🎯 Project Objectives

- To calculate charges for different bank transfer methods.
- To calculate GST on transfer charges.
- To generate short and detailed transaction receipts.
- To demonstrate inheritance and runtime polymorphism.
- To implement virtual functions and function overriding.
- To process multiple bank transfers using base-class pointers.

---

## ✨ Features

- Supports NEFT, RTGS and IMPS transfers.
- Automatically calculates transfer charges.
- Calculates 18% GST on transaction charges.
- Generates short transaction receipts.
- Generates detailed transaction receipts.
- Validates minimum and maximum transfer limits.
- Processes four bank transfers in one execution.
- Console-based application with a simple interface.
- Uses Object-Oriented Programming concepts.

---

## 🛠️ Technologies Used

| Technology | Description |
|---|---|
| Language | C++ |
| Compiler | GCC / MinGW |
| IDE | Visual Studio Code |
| Application Type | Console-Based |
| Header Files | iostream, iomanip, string, vector, memory |

---

## 📂 Project Structure

```text
Interbank_Transfer_Calculator/
│
├── main.cpp
│
└── README.md
```

---

## 💰 Transfer Charge Details

The following illustrative charge slabs are used in this project.

### 1. NEFT Charges

| Transfer Amount | Base Charge |
|---|---:|
| Up to ₹10,000 | ₹2.50 |
| ₹10,001 – ₹1,00,000 | ₹5.00 |
| ₹1,00,001 – ₹2,00,000 | ₹15.00 |
| Above ₹2,00,000 | ₹25.00 |

### 2. RTGS Charges

| Transfer Amount | Base Charge |
|---|---:|
| ₹2,00,000 – ₹5,00,000 | ₹25.00 |
| Above ₹5,00,000 | ₹50.00 |

Minimum transfer amount: ₹2,00,000.

### 3. IMPS Charges

| Transfer Amount | Base Charge |
|---|---:|
| Up to ₹1,000 | ₹2.50 |
| ₹1,001 – ₹1,00,000 | ₹5.00 |
| Above ₹1,00,000 | ₹15.00 |

Maximum transfer amount: ₹5,00,000.

**GST Rate: 18%**

Note: These charge slabs and GST assumptions are illustrative values for this academic project and are not official bank tariffs.

---

## 🧠 OOP Concepts Implemented

| OOP Concept | Implementation |
|---|---|
| Class and Object | Transfer, NEFTTransfer, RTGSTransfer, IMPSTransfer and TransferDesk |
| Inheritance | Derived transfer classes inherit from Transfer |
| Virtual Functions | Virtual charge() function |
| Function Overriding | Each derived class overrides charge() |
| Constant Member | const double gstRate |
| Constructors | Used to initialize transfer details |
| Function Overloading | Two printReceipt() functions |
| Runtime Polymorphism | Base-class pointers process different transfer objects |
| Abstraction | Transfer is an abstract base class |

---

## 💻 Complete Source Code

Create a file named `main.cpp` and paste the following code.

```cpp
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// BASE CLASS: TRANSFER

class Transfer
{
protected:
    string sender;
    string receiver;
    double amount;

    const double gstRate;

public:

    Transfer(string s, string r, double a)
        : sender(s), receiver(r), amount(a), gstRate(0.18)
    {
    }

    virtual double charge() const = 0;

    virtual ~Transfer()
    {
    }

    double calculateGST() const
    {
        return charge() * gstRate;
    }

    double totalCharge() const
    {
        return charge() + calculateGST();
    }

    string getSender() const
    {
        return sender;
    }

    string getReceiver() const
    {
        return receiver;
    }

    double getAmount() const
    {
        return amount;
    }

    double getGSTRate() const
    {
        return gstRate;
    }

    virtual string getTransferType() const = 0;
};


// DERIVED CLASS: NEFT TRANSFER

class NEFTTransfer : public Transfer
{
public:

    NEFTTransfer(string s, string r, double a)
        : Transfer(s, r, a)
    {
    }

    double charge() const override
    {
        if (amount <= 10000)
            return 2.50;

        else if (amount <= 100000)
            return 5.00;

        else if (amount <= 200000)
            return 15.00;

        else
            return 25.00;
    }

    string getTransferType() const override
    {
        return "NEFT";
    }
};


// DERIVED CLASS: RTGS TRANSFER

class RTGSTransfer : public Transfer
{
public:

    RTGSTransfer(string s, string r, double a)
        : Transfer(s, r, a)
    {
    }

    double charge() const override
    {
        if (amount <= 500000)
            return 25.00;

        else
            return 50.00;
    }

    string getTransferType() const override
    {
        return "RTGS";
    }
};


// DERIVED CLASS: IMPS TRANSFER

class IMPSTransfer : public Transfer
{
public:

    IMPSTransfer(string s, string r, double a)
        : Transfer(s, r, a)
    {
    }

    double charge() const override
    {
        if (amount <= 1000)
            return 2.50;

        else if (amount <= 100000)
            return 5.00;

        else
            return 15.00;
    }

    string getTransferType() const override
    {
        return "IMPS";
    }
};


// TRANSFER DESK CLASS

class TransferDesk
{
public:

    // SHORT RECEIPT

    void printReceipt(const Transfer& t)
    {
        cout << "\n----------------------------------\n";
        cout << "       TRANSFER RECEIPT\n";
        cout << "----------------------------------\n";

        cout << "Transfer Type : " << t.getTransferType() << endl;

        cout << "Sender        : " << t.getSender() << endl;

        cout << "Receiver      : " << t.getReceiver() << endl;

        cout << "Amount        : Rs. "
             << fixed << setprecision(2) << t.getAmount() << endl;

        cout << "Total Charges : Rs. "
             << t.totalCharge() << endl;

        cout << "----------------------------------\n";
    }


    // DETAILED RECEIPT (FUNCTION OVERLOADING)

    void printReceipt(const Transfer& t, const string& details)
    {
        cout << "\n==========================================\n";
        cout << "          DETAILED BANK RECEIPT\n";
        cout << "==========================================\n";

        cout << "Transfer Mode     : " << t.getTransferType() << endl;

        cout << "Sender Name       : " << t.getSender() << endl;

        cout << "Receiver Name     : " << t.getReceiver() << endl;

        cout << "Transfer Amount   : Rs. "
             << fixed << setprecision(2) << t.getAmount() << endl;

        cout << "Base Transfer Fee : Rs. "
             << t.charge() << endl;

        cout << "GST Rate          : "
             << t.getGSTRate() * 100 << "%" << endl;

        cout << "GST Amount        : Rs. "
             << t.calculateGST() << endl;

        cout << "Total Charges     : Rs. "
             << t.totalCharge() << endl;

        cout << "Total Deduction   : Rs. "
             << t.getAmount() + t.totalCharge() << endl;

        cout << "Receipt Details   : " << details << endl;

        cout << "==========================================\n";
    }
};


// MAIN FUNCTION

int main()
{
    TransferDesk desk;

    vector<unique_ptr<Transfer>> transfers;

    int choice;
    string sender, receiver;
    double amount;

    cout << "==========================================\n";
    cout << "   INTERBANK TRANSFER CHARGE CALCULATOR\n";
    cout << "==========================================\n";

    cout << "\nEnter details for 4 bank transfers.\n";

    for (int i = 1; i <= 4; i++)
    {
        cout << "\n----------------------------------\n";
        cout << "       TRANSFER NUMBER " << i << endl;
        cout << "----------------------------------\n";

        cout << "Enter Sender Name: ";
        getline(cin >> ws, sender);

        cout << "Enter Receiver Name: ";
        getline(cin >> ws, receiver);

        cout << "\nSelect Transfer Type:\n";
        cout << "1. NEFT Transfer\n";
        cout << "2. RTGS Transfer\n";
        cout << "3. IMPS Transfer\n";

        cout << "Enter Choice: ";
        cin >> choice;

        cout << "Enter Transfer Amount (Rs.): ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Invalid amount! Please enter a positive amount.\n";
            i--;
            continue;
        }

        if (choice == 1)
        {
            transfers.push_back(
                make_unique<NEFTTransfer>(sender, receiver, amount)
            );
        }

        else if (choice == 2)
        {
            if (amount < 200000)
            {
                cout << "RTGS minimum transfer amount is Rs. 2,00,000.\n";
                i--;
                continue;
            }

            transfers.push_back(
                make_unique<RTGSTransfer>(sender, receiver, amount)
            );
        }

        else if (choice == 3)
        {
            if (amount > 500000)
            {
                cout << "IMPS maximum transfer amount is Rs. 5,00,000.\n";
                i--;
                continue;
            }

            transfers.push_back(
                make_unique<IMPSTransfer>(sender, receiver, amount)
            );
        }

        else
        {
            cout << "Invalid choice! Try again.\n";
            i--;
            continue;
        }

        cout << "\nTransfer recorded successfully!\n";
    }


    // PRINT ALL FOUR TRANSFER RECEIPTS

    cout << "\n\n==========================================\n";
    cout << "          ALL TRANSFER RECEIPTS\n";
    cout << "==========================================\n";

    for (int i = 0; i < transfers.size(); i++)
    {
        cout << "\nReceipt Number: " << i + 1 << endl;

        if (i % 2 == 0)
        {
            desk.printReceipt(*transfers[i]);
        }
        else
        {
            desk.printReceipt(
                *transfers[i],
                "Transaction Successfully Processed"
            );
        }
    }

    cout << "\n==========================================\n";
    cout << "       ALL TRANSFERS COMPLETED!\n";
    cout << "==========================================\n";

    return 0;
}
```

---

## ▶️ How to Run the Project

### Step 1: Install Requirements

Install:
- Visual Studio Code
- C++ compiler (GCC / MinGW)

### Step 2: Open Project Folder

Open `Interbank_Transfer_Calculator` in VS Code.

### Step 3: Open Terminal

Use:

```bash
Ctrl + `
```

### Step 4: Compile the Program

```bash
g++ -std=c++14 main.cpp -o project.exe
```

### Step 5: Run the Program

For Windows PowerShell:

```powershell
.\project.exe
```

---

## 🧪 Sample Input

The following sample transactions can be used to test the application.

| Transfer | Sender | Receiver | Type | Amount |
|---|---|---|---|---:|
| 1 | Amit | Rahul | IMPS | ₹51,000 |
| 2 | Sahil | Nihal | IMPS | ₹51,000 |
| 3 | Krish | Sourabh | NEFT | ₹78,000 |
| 4 | Krishna | Himanshu | RTGS | ₹2,51,036 |

### Transfer Type Selection

```text
1 = NEFT
2 = RTGS
3 = IMPS
```

---

## 📊 Expected Output

| Transfer | Base Charge | GST (18%) | Total Charge |
|---|---:|---:|---:|
| IMPS | ₹5.00 | ₹0.90 | ₹5.90 |
| IMPS | ₹5.00 | ₹0.90 | ₹5.90 |
| NEFT | ₹5.00 | ₹0.90 | ₹5.90 |
| RTGS | ₹25.00 | ₹4.50 | ₹29.50 |

The application generates:
- Short receipts for transfers 1 and 3.
- Detailed receipts for transfers 2 and 4.

---

## 📁 Future Improvements

- Add transaction ID generation.
- Add date and time to receipts.
- Store transaction history in a file.
- Add customer account numbers.
- Add more payment methods.

---

## 🏁 Conclusion

The Interbank Transfer Charge Calculator is a simple C++ console application that demonstrates the practical use of Object-Oriented Programming in banking applications.

It successfully calculates NEFT, RTGS and IMPS transfer charges, applies GST and generates transaction receipts.

The project fulfills the requirements of problem statement P322 and provides practical implementation of inheritance, virtual functions, function overriding, constant members, constructors, function overloading and runtime polymorphism.

---

## 👨‍💻 Author

**Project Name:** Interbank Transfer Charge Calculator

**Problem Statement:** P322

**Programming Language:** C++

**Project Type:** Console-Based Application

**Domain:** Banking Applications