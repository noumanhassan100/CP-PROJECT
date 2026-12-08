
#ifndef EXPORTGUARD_H
#define EXPORTGUARD_H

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

void clearInput();
string getText(string message);
double getAmount(string message, bool allowZero);
int getQuantity();
void enterDeal(ExportDeal* deal, int id);

void calculateDeal(ExportDeal* deal);

void displayReport(ExportDeal* deal);
void saveReport(ExportDeal* deal);

#endif

