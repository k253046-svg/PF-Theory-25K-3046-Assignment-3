#include <stdio.h>

double calculateRepayment(double loan, double rate, int yrs, double instal, double extra)
{
    if (loan <= 0 || yrs == 0)
        return 0;
    double interest = loan * rate / 100;
    double updatedLoan = loan + interest - instal - extra;
    if (updatedLoan < 0)
        updatedLoan = 0;
    printf("Year %d: Remaining loan = %.2lf\n", yrs, updatedLoan);
    return instal + extra + calculateRepayment(updatedLoan, rate, yrs - 1, instal, extra);
}
int main()
{
    double loan = 100000;
    double interestRate = 5;
    int years = 3;
    double yearlyInstallment = 30000;
    double extraPayment = 5000;
    double total = calculateRepayment(loan, interestRate, years, yearlyInstallment, extraPayment);
    printf("Total repayment in %d years = %.2lf\n", years, total);
    return 0;
}

