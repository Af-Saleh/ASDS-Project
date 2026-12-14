#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "UI.h"
#include "bill.h"
#include "Date.h"
#include "history.h"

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

struct User currrent_user;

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
    char *menu[] = {"new bill","bill history","about","Exit"};
    char *colors[] = {green,
                      green,
                      green,
                      red};
    return menus(51 , 4 , "main menu" , menu , colors , white , white);
}

char* login_name(){
    return input(50 , "Enter your name :" , white , green , white , only_alphabet() , alphabet);
}

char* login_password(){
    return input(50 , "Enter your password :" , white , green , white , only_numbers() , numbers);
}

int there_is_name(char name[]){
    return extract_passwords(name) != NULL ;
}

int is_password(const char name[20], const char password[]) {
    char (*passwords)[20] = extract_passwords(name);
    if (passwords == NULL) return 0;

    for (int i = 0; passwords[i][0] != '\0'; i++) {
        if (strcmp(password, passwords[i]) == 0) return 1;
    }

    return 0;
}

char* inp_date(){
    return input(50 , "Enter the date of the bill: " , white , green , white , date_inp() , floats);
}

int login(int attempts) {
    char saved_name[30] , saved_password[30];

    int found = 0;
    for (int i = 0; i < attempts; i++) {
        char *entered_name = login_name();
        if (entered_name == NULL) return 0;

        strcpy(saved_name, entered_name);  /* Save before the next input call. */

        if (there_is_name(saved_name)) {
            found = 1;
            break;
        }
    }

    if (!found) return 0;

    for (int i = 0; i < attempts; i++) {
        char *password = login_password();
        if (password == NULL) return 0;

        if (is_password(saved_name, password)) {
            strcpy(saved_password , password);
            currrent_user = find_user(saved_name , saved_password);
            return 1;}
    }

    return 0;
}



void ThankYou(){
    printf("%s%s%s" , line(50 , white , 1) , centered(50 , "Thank You For using Our App !" , white , red , 1 , 1) , line(50 , white , 1));
}

int signin() {
    struct User usr = {0};
    char *entered_name =
        input(50, "Enter your name :", white, green, white,
              only_alphabet(), alphabet);
    if (entered_name == NULL) return 0;
    strcpy(usr.name, entered_name);
    char *entered_password =
        input(50, "Enter your password :", white, green, white,
              only_numbers(), numbers);
    if (entered_password == NULL) return 0;
    strcpy(usr.password, entered_password);
    new_account(usr);
    initialized(usr);
    currrent_user = usr;
    return 1;
}


char (*BILL(float inputs[] , char datee[]))[300]{
    
    int lengths[5] = {14, 18, 28, 12, 14}; 
    int columns = 5;
    int bill_rows = 7;

    char color[] = white ;
    char data[7][5][20];
    char header[5][20] = {
    "Service",
    "Input data",
    "Amount before tax",
    "VAT",
    "Total"
};
    char (*elec)[20] = electricity(inputs[0]);
    char (*waterr)[20] = Water(inputs[2]);
    char (*internet)[20] = Internet(inputs[4]);
    char (*Telephone)[20] = telephone(inputs[3]);
    char (*GAS)[20] = gas(inputs[1]);
    char Total[5][20] = {"Total" , " "};

    for(int i = 2 ; i < 5 ; i++){
        strcpy(Total[i] , totaL(elec[i] , waterr[i] , internet[i] , Telephone[i] , GAS[i]));
    }
    
    for (int i = 0; i < 5; i++) {
        strcpy(data[0][i], header[i]);
        strcpy(data[1][i], elec[i]);
        strcpy(data[2][i], waterr[i]);
        strcpy(data[3][i], GAS[i]);
        strcpy(data[4][i], Telephone[i]);
        strcpy(data[5][i], internet[i]);
        strcpy(data[6][i], Total[i]);
    }

    char *header_colors[5]      = {white, white, white, white, white};
    char *electricity_colors[5] = {yellow, yellow, yellow, yellow, yellow};
    char *gas_colors[5]         = {red, red, red, red, red};
    char *water_colors[5]       = {blue, blue, blue, blue, blue};
    char *telephone_colors[5]   = {green, green, green, green, green};
    char *internet_colors[5]    = {cyan, cyan, cyan, cyan, cyan};
    char *Total_colors[5]       = {white, white, white, white, white};

    char **colors[7] = {
    header_colors,
    electricity_colors,
    water_colors,
    gas_colors,
    telephone_colors,
    internet_colors,
    Total_colors,
};

    return bill(lengths, color, colors, columns, bill_rows, data, datee);
}

float electr(){
    return atof(input(50 , "Enter the amount of electricity : ", white , green , white , float_nums() , floats));
}

float watrr(){
    return atof(input(50 , "Enter the amount of water : ", white , green , white , float_nums() , floats));
}

float GAs(){
    return atof(input(50 , "Enter the amount of gas : ", white , green , white , float_nums() , floats));
}

float tel(){
    return atof(input(50 , "Enter the amount of Telephone : ", white , green , white , float_nums() , floats));
}

float intrnet(){
    char *elemnts[] = {"4 Mbps" , "8 Mbps" , "20 Mbps"};
    char *colors[] = {green , green , green};
    return (float)(menus(50 , 3 , "Enter the amount of Internet : " , elemnts , colors , yellow , white));
}

int new_bill(){
    
}

int main(){
    while (1)
    {
        int acc = account_menu();
        if (acc == 2) break;
        if (acc == 0)
        {
            if (login(3)){
                int mm = main_menu();
                if (mm == 0){
                    intrnet();
                }
            }
            else continue;
        }
        if (acc == 1){
            if (signin())
            {
                int mm = main_menu();
                if (mm == 0){
                    intrnet();
                }
            }
            else continue;
        }
    }
    clear_page();
    ThankYou();
    print_Bill(BILL((float[]){250, 180, 30, 130, 8}, "01/01/2026"));
    return 0;
}