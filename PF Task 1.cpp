#include <stdio.h>
int i = 1;

float calrepay(float loan, float intrate, int years){
    if(loan <= 0 || years == 0){
        printf("Loan fully repaid or no years remaining. \n");
        return 0;
    }
    float interest = loan * intrate;
    

    float yearlypayment = 3000;
    float remaining = loan + interest - yearlypayment;
    if(remaining < 0){
        remaining = 0;
    } 
    printf("year : %d\n Remaining loan : %.2f\n", i, remaining);
        i++;
    return yearlypayment + calrepay(remaining, intrate, years-1);
    
}

int main(){
    int  years = 3;
    float intrate = 0.05;
    float loan = 100000;
    
    float totalrepaid = calrepay(loan, intrate, years);
    printf("Total paid in %d years is : %.2f" ,years, totalrepaid);
    
    return 0;
}

//General case:
// int i=1;
// float calrepay(float loan, float intrate, int years){
//     if(loan <= 0 || years == 0){
//         printf("Loan fully repaid or no years remaining. \n");
//         return 0;
//     }
//     float interest = loan * intrate;
//     float tpayment = interest + loan;
//     float yearlypayment = tpayment/years;
//     float remaining = tpayment - yearlypayment;
//     if(remaining < 0) remaining = 0;
//     printf("year : %d\n Remaining loan : %.2f\n", i, remaining);
//        i++;
        
//     return yearlypayment + calrepay(remaining, intrate, years-1);
    
// }

// int main(){
//     int  years;
//     float intrate, loan;
//     printf("Enter the total loan given:\n");
//     scanf("%f",&loan);
//     printf("Enter the interest rate:\n");
//     scanf("%f",&intrate);
//     printf("Enter the total years to repay:\n");
//     scanf("%d",&years);
    
//     float totalrepaid = calrepay(loan, intrate, years);
//     printf("Total paid in %d years is : %.2f" ,years, totalrepaid);
    
//     return 0;
// }
