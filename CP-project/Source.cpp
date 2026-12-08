
#include "ExportGuard.h"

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
