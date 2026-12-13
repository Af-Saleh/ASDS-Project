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
        "|         ***DEVELOPERS***          |",
        "-------------------------------------",
        "|           AFROUN SALAH            |",
        "-------------------------------------",
        "|           RAHAL ZAKARIA           |",
        "-------------------------------------",
        "|          KASMI OUSSAMA            |",
        "------------------------------
