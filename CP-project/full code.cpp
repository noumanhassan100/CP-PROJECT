#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <limits>
#include <cmath>

using namespace std;

const int MAX_DEALS = 20;
const int EXPENSE_COUNT = 7;

struct ExportDeal
{
    int dealID;
    string productName;
    string destinationCountry;
    int quantity;

    double sellingPrice;
    double manufacturingCost;

    double expenses[EXPENSE_COUNT];

    double totalCost;
    double revenue;
    double profit;
    double margin;
    double breakEvenPrice;

    string risk;
    string recommendation;
};

// Nauman's Functions

void clearInput()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string getText(string message)
{
    string value;

    do
    {
        cout << message;
        getline(cin, value);

        if (value.empty())
        {
            cout << "Input cannot be empty. Try again.\n";
        }

    } while (value.empty());

    return value;
}

double getAmount(string message, bool allowZero)
{
    double amount;

    while (true)
    {
        cout << message;

        if (!(cin >> amount))
        {
            cout << "Invalid input! Enter a number.\n";
            clearInput();
            continue;
        }

        clearInput();

        if (amount < 0 || (!allowZero && amount == 0))
        {
            cout << "Invalid amount! Try again.\n";
            continue;
        }

        return amount;
    }
}

int getQuantity()
{
    int quantity;

    while (true)
    {
        cout << "Enter order quantity: ";

        if (!(cin >> quantity))
        {
            cout << "Invalid input! Enter a whole number.\n";
            clearInput();
            continue;
        }

        clearInput();

        if (quantity <= 0)
        {
            cout << "Quantity must be greater than zero.\n";
            continue;
        }

        return quantity;
    }
}

void enterDeal(ExportDeal* deal, int id)
{
    cout << "\n====================================\n";
    cout << "        ENTER EXPORT DEAL DETAILS\n";
    cout << "====================================\n";

    deal->dealID = id;
    deal->productName = getText("Enter product name: ");
    deal->destinationCountry = getText("Enter destination country: ");
    deal->quantity = getQuantity();

    deal->sellingPrice =
        getAmount("Enter selling price per unit: ", false);

    deal->manufacturingCost =
        getAmount("Enter manufacturing cost per unit: ", false);

    string expenseNames[EXPENSE_COUNT] =
    {
        "Shipping cost: ",
        "Packaging cost: ",
        "Documentation cost: ",
        "Insurance cost: ",
        "Taxes and duties: ",
        "Bank/payment charges: ",
        "Other expenses: "
    };

    cout << "\nEnter Additional Expenses\n";

    for (int i = 0; i < EXPENSE_COUNT; i++)
    {
        deal->expenses[i] = getAmount(expenseNames[i], true);
    }
}

// Musfira's Function

void calculateDeal(ExportDeal* deal)
{
    double additionalExpenses = 0;

    for (int i = 0; i < EXPENSE_COUNT; i++)
    {
        additionalExpenses += deal->expenses[i];
    }

    double manufacturingTotal =
        deal->quantity * deal->manufacturingCost;

    deal->totalCost =
        manufacturingTotal + additionalExpenses;

    deal->revenue =
        deal->quantity * deal->sellingPrice;

    deal->profit =
        deal->revenue - deal->totalCost;

    deal->breakEvenPrice =
        deal->totalCost / deal->quantity;

    deal->margin =
        (deal->profit / deal->revenue) * 100;

    if (deal->profit < -0.005)
    {
        deal->risk = "HIGH - LOSS";
        deal->recommendation = "REJECT OR REWORK DEAL";
    }
    else if (fabs(deal->profit) < 0.005)
    {
        deal->risk = "HIGH - NO PROFIT";
        deal->recommendation = "NEGOTIATE HIGHER PRICE";
    }
    else if (deal->margin < 10)
    {
        deal->risk = "HIGH - LOW MARGIN";
        deal->recommendation = "NEGOTIATE BETTER PRICE";
    }
    else if (deal->margin < 20)
    {
        deal->risk = "MODERATE";
        deal->recommendation = "REVIEW EXPENSES";
    }
    else
    {
        deal->risk = "LOW FINANCIAL RISK";
        deal->recommendation = "DEAL CAN BE ACCEPTED";
    }
}

// Noor's Functions

void displayReport(ExportDeal* deal)
{
    cout << "\n\n====================================\n";
    cout << "          EXPORTGUARD REPORT\n";
    cout << "====================================\n";

    cout << fixed << setprecision(2);

    cout << "Deal ID: " << deal->dealID << endl;
    cout << "Product: " << deal->productName << endl;
    cout << "Destination: " << deal->destinationCountry << endl;
    cout << "Quantity: " << deal->quantity << endl;

    cout << "\n---------- FINANCIAL DETAILS ----------\n";

    cout << "Selling Price Per Unit: $"
        << deal->sellingPrice << endl;

    cout << "Manufacturing Cost Per Unit: $"
        << deal->manufacturingCost << endl;

    string expenseNames[EXPENSE_COUNT] =
    {
        "Shipping",
        "Packaging",
        "Documentation",
        "Insurance",
        "Taxes and Duties",
        "Bank/Payment",
        "Other Expenses"
    };

    for (int i = 0; i < EXPENSE_COUNT; i++)
    {
        cout << expenseNames[i] << ": $"
            << deal->expenses[i] << endl;
    }

    cout << "\n---------- ANALYSIS RESULTS ----------\n";

    cout << "Total Cost: $" << deal->totalCost << endl;
    cout << "Expected Revenue: $" << deal->revenue << endl;

    if (deal->profit >= 0)
    {
        cout << "Net Profit: $" << deal->profit << endl;
    }
    else
    {
        cout << "Net Loss: $" << -deal->profit << endl;
    }

    cout << "Profit Margin: " << deal->margin << "%" << endl;

    cout << "Break-even Selling Price: $"
        << deal->breakEvenPrice << endl;

    cout << "\n---------- RISK ASSESSMENT ----------\n";

    cout << "Risk Level: " << deal->risk << endl;
    cout << "Recommendation: " << deal->recommendation << endl;

    cout << "====================================\n";
}

void saveReport(ExportDeal* deal)
{
    ofstream file("ExportGuard_Reports.txt", ios::app);

    if (!file)
    {
        cout << "\nError! Report could not be saved.\n";
        return;
    }

    file << fixed << setprecision(2);

    file << "\n====================================\n";
    file << "      EXPORTGUARD REPORT\n";
    file << "====================================\n";

    file << "Deal ID: " << deal->dealID << endl;
    file << "Product: " << deal->productName << endl;
    file << "Destination: " << deal->destinationCountry << endl;
    file << "Quantity: " << deal->quantity << endl;

    file << "\nSelling Price Per Unit: $"
        << deal->sellingPrice << endl;

    file << "Manufacturing Cost Per Unit: $"
        << deal->manufacturingCost << endl;

    string expenseNames[EXPENSE_COUNT] =
    {
        "Shipping",
        "Packaging",
        "Documentation",
        "Insurance",
        "Taxes and Duties",
        "Bank/Payment",
        "Other Expenses"
    };

    for (int i = 0; i < EXPENSE_COUNT; i++)
    {
        file << expenseNames[i] << ": $"
            << deal->expenses[i] << endl;
    }

    file << "\nTotal Cost: $" << deal->totalCost << endl;
    file << "Expected Revenue: $" << deal->revenue << endl;
    file << "Profit/Loss: $" << deal->profit << endl;
    file << "Profit Margin: " << deal->margin << "%" << endl;

    file << "Break-even Price: $"
        << deal->breakEvenPrice << endl;

    file << "Risk Level: " << deal->risk << endl;
    file << "Recommendation: " << deal->recommendation << endl;

    file << "====================================\n";

    file.close();

    cout << "\nReport saved successfully!\n";
}

// Main Function

int main()
{
    ExportDeal deals[MAX_DEALS];

    int dealCount = 0;
    char choice;

    cout << "====================================\n";
    cout << "        WELCOME TO\n";
    cout << "            EXPORTGUARD\n";
    cout << " Export Deal Profit & Risk Analyzer\n";
    cout << "====================================\n";

    do
    {
        if (dealCount >= MAX_DEALS)
        {
            cout << "\nMaximum deal limit reached.\n";
            break;
        }

        enterDeal(&deals[dealCount], dealCount + 1001);
        calculateDeal(&deals[dealCount]);
        displayReport(&deals[dealCount]);
        saveReport(&deals[dealCount]);

        dealCount++;

        cout << "\nAnalyse another deal? (Y/N): ";
        cin >> choice;
        clearInput();

    } while (choice == 'Y' || choice == 'y');

    cout << "\nThank you for using ExportGuard.\n";

    return 0;
}