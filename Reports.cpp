#include "ExportGuard.h"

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
