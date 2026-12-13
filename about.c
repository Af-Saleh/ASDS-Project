#include <stdio.h>
#include <stdlib.h>

void checkbalance(float balance);    
float deposit();   
float withdraw(float balance);


 int main(){
    int choice ;
    float balance;

    printf("**WELCOMR TO THE BANK**");

    do{
        printf("\nselect an option: \n");
        printf("\n1. check balance\n");
        printf("2.deposit money\n");
        printf("3.withdraw money\n");
        printf("4. exit\n");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            checkbalance(balance);
            break;
        case 2:
            balance =  balance + deposit();
            break;
        case 3:
            balance = balance - withdraw(balance);
            break;
        case 4:
            printf("thank you for using 0ur bank \n");
            break;
        default:
            printf("invalide option\n");
            break;
        }
    }while(choice != 4);
    return 0;
}
void checkbalance(float balance){
    
}
float deposit(){
    ret
