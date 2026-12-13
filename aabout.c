#include <stdio.h>
#include <stdlib.h>
#include <conio.h>

int display_menu(){
    int n;
printf("about the bill programme");
do{
    system("cls");
    printf("enter the number of the question you want to ask\n");
    printf("1.What is a factory bill program?\n");
    printf("2.When can we use this program?\n");
    printf("3.What information does the program need?\n");
    printf("4.Why is this program useful?\n");
    printf("5.who are the developers\n");
    scanf("%d", &n);
}while(n<1 || n>5);
return n ;
}
void about(){
    int i;
    const char *text[] = {
        "-------------------------------------",
        "|         ***DVELOPERS***           |",
        "-------------------------------------",
        "|           AFROUN SALAH            |",
        "-------------------------------------",
        "|           RAHAL ZAKARIA           |",
        "-------------------------------------",
        "|          KASMI OUSSAMA            |",
        "-------------------------------------",
        "|          KHIMOUZI RAYAN           |",
        "-------------------------------------",
        "|            SMILI RAMY             |",
        "-------------------------------------",
    };
    for (int i = 0; i < 13; i++) {
    printf("%s\n", text[i]);
}
}
int main(){
    while(1){int n = display_menu();
    switch (n)
    {
    case  1:
        printf("A factory bill program is a computer program that helps prepare bills when a factory sells products. The user enters details such as the product name, quantity, and price per item. The program uses those details to calculate the amount the customer needs to pay and displays the result as a bill\n");
        break;
    case 2:
        printf("We can use it whenever a factory sells products to a customer, shop, or another business. For example, if a factory sells 20 chairs, the worker can enter the quantity and price into the program to calculate the bill\n");
        break;
    case 3:
        printf("The program needs the customer’s name or account number and the charges for each service: electricity, telephone, water, gas, and internet. It can also ask for the billing period and any previous unpaid amount. Then it adds the charges together to show the total bill\n");
        break;
    case 4:
        printf("It can make bill calculations faster and easier. It also helps reduce arithmetic mistakes and makes bills clearer by putting the sale details and total together. The program is useful for preparing bills\n");
        break;
    case 5:
    about();
    }
    getch();}
    return 0;
}
