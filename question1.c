#include <stdio.h>
float calculateRepayment(float loan, float interestRate, int years,float installment) {
    
    if (years == 0 || loan <= 0) {
        return 0; 
    }

    loan =loan- installment;
    if (loan > 0) {
        loan = loan + (loan * interestRate / 100.0);
    }

    printf("Year %d: Remaining loan = %f\n", years, loan);

  
    return installment + calculateRepayment(loan, interestRate, years - 1, installment);
}

int main() {
   float loan, interestRate, installment;
    int years;  
    printf("Enter loan amount: ");
    scanf("%f", &loan);
    printf("Enter yearly interest rate (%%): ");
    scanf("%f", &interestRate);
    printf("Enter number of years: ");
    scanf("%d", &years);
    printf("Enter fixed yearly installment: ");
    scanf("%f", &installment);
    printf("\nLoan Repayment Schedule:\n");
    float totalRepayment = calculateRepayment(loan, interestRate, years, installment);
    printf("\nTotal repayment over %d years = %f\n", years, totalRepayment);
    return 0;
}

////Why recursion works here?
//Each recursive call represents one year of repayment.
//The function automatically keeps track of the loan state .
//The base case ensures the recursion stops when the loan is cleared or years run out.
//Adding extra yearly payments is easy,just subtract them before applying interest in each recursive step.



//TRACING FOR LOAN=100000,INTERST=5%,YEARS=3

//#include <stdio.h>
//
//float calculateRepayment(float loan, float interestRate, int years, float installment) {
//    
//    if (years == 0 || loan <= 0) {
//        return 0; 
//    }
//    loan=loan- installment;
//    if (loan > 0) {
//        loan = loan + (loan * interestRate / 100.0);
//    }
//
//    printf("Year %d: Remaining loan = %f\n", years, loan);
//    return installment + calculateRepayment(loan, interestRate, years - 1, installment);
//}
//
//int main() {
//    float loan = 100000;       
//    float interestRate = 5;    
//    int years = 3;              
//    float installment = 30000;
//    printf("Loan Repayment Schedule:\n");
//    float totalRepayment = calculateRepayment(loan, interestRate, years, installment);
//
//    printf("\nTotal repayment over %d years = %f\n", years, totalRepayment);
//
//    return 0;
//}
//
