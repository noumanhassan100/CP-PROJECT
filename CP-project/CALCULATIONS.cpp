#include "ExportGuard.h"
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