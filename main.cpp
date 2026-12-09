
#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
using namespace std;

// ==========================================
// BASE CLASS: TRANSFER
// ==========================================

class Transfer
{
protected:
    string sender;
    string receiver;
    double amount;

    const double gstRate;

public:

    // Constructor
    Transfer(string s, string r, double a)
        : sender(s), receiver(r), amount(a), gstRate(0.18)
    {
    }

    // Virtual function
    virtual double charge() const = 0;

    // Virtual destructor
    virtual ~Transfer()
    {
    }

    // Calculate GST
    double calculateGST() const
    {
        return charge() * gstRate;
    }

    // Calculate total charge
    double totalCharge() const
    {
        return charge() + calculateGST();
    }

    // Getters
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


// ==========================================
// DERIVED CLASS: NEFT TRANSFER
// ==========================================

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


// ==========================================
// DERIVED CLASS: RTGS TRANSFER
// ==========================================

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


// ==========================================
// DERIVED CLASS: IMPS TRANSFER
// ==========================================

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


// ==========================================
// TRANSFER DESK CLASS
// ==========================================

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


// ==========================================
// MAIN FUNCTION
// ==========================================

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


    // ======================================
    // PRINT ALL FOUR TRANSFER RECEIPTS
    // ======================================

    cout << "\n\n==========================================\n";
    cout << "          ALL TRANSFER RECEIPTS\n";
    cout << "==========================================\n";

    for (int i = 0; i < transfers.size(); i++)
    {
        cout << "\nReceipt Number: " << i + 1 << endl;

        // Short receipt for odd transfers
        if (i % 2 == 0)
        {
            desk.printReceipt(*transfers[i]);
        }

        // Detailed receipt for even transfers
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
