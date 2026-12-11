#include <stdio.h>
#include <string.h>
#include "UI.h"
//#include "history.h"
#define red     "\033[31m"
#define green   "\033[32m"
#define yellow  "\033[33m"
#define blue    "\033[34m"
#define cyan    "\033[36m"
#define reset   "\033[0m"
#define white   "\033[37m"
#define bold    "\033[1m"

#define numbers 10
#define floats 11
#define alphabet 53

int account_menu()
{
    char *menu[] = {"Log in",
                    "Sign in",
                    "Exit"};
    char *colors[] = {green,
                    green,
                    red};
    return menus(51, 3 , "account" , menu , colors , blue , white);
}

int main_menu(){
    char *menu[] = {"new bill","option","bill history","about","Exit"};
    char *colors[] = {green,
                      green,
                      green,
                      green,
                      red};
    return menus(51 , 5 , "main menu" , menu , colors , white , white);
}

char* login_name(){
    return input(50 , "Enter your name :" , white , green , white , only_alphabet() , alphabet);
}

char* login_password(){
    return input(50 , "Enter your password :" , white , green , white , only_numbers() , numbers);
}

int there_is_name(char name[]){
    char names[] = "saleh";
    if (!strcmp(name , names))return 1;
    return 0;
}

int is_password(char name[] , char password[]){
    char passwords[] = "1";
    if (!strcmp(password , passwords)) return 1;
    return 0;
}

int login(int attempts){
    int lgnm=0;
    int lgpswrd = 0;
    char *name ;
    char *password;
    for (int i = 0; i < attempts ; i++)
    {
        name = login_name();
        if (name == NULL) return 0;
        lgnm = there_is_name(name);
        if (lgnm == 1) break;
    }
    if (!lgnm) return 0;
    for (int i = 0; i < attempts ; i++)
    {
        password = login_password();
        if (password == NULL) return 0;
        lgpswrd = is_password(name , password);
        if (lgpswrd == 1) return 1 ;
    }
    return 0 ;
}

void ThankYou(){
    printf("%s%s%s" , line(50 , white , 1) , centered(50 , "Thank You For using Our App" , white , red , 1 , 1) , line(50 , white , 1));
}

int main(){
    while (1)
    {
        int acc = account_menu();
        if (acc == 2) break;
        if (acc == 0)
        {
            if (login(3)){
                main_menu();
            }
            else continue;
        }

    }
    clear_page();
    ThankYou();
    return 0;
}
