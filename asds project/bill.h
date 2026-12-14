#ifndef BILL_H_INCLUDED
#define BILL_H_INCLUDED
#include <stdlib.h>
#include "UI.h"

char (*bill(int lengths[] , char color[] , char** colors[] , int rows , int lines , char data[][5][20] , char date[]))[300] {
    clear_page();
    static char ln[50][300];
    char dt[50] = "Date: ";
    int all_bold[50];
    for (int i = 0; i < rows ; i++) all_bold[i] = 1 ;
    strcat(dt , date);
    for (int i = 0; i < 50 ; i++) ln[i][0] = '\0';
    strcat(ln[0] , line(len(lengths , rows) , color , 1));
    strcat(ln[1] , centered(len(lengths , rows) , dt , color , white , 1 , 1));
    strcat(ln[2] , separated_line(lengths , rows , color , 1));
    for (int i = 0 ; i < 2*lines ; i+=2 )
    {
        strcat(ln[3+i] , table_line(lengths , rows , data[i/2] , colors[i/2] , color , 1 , all_bold));
        strcat(ln[4+i] , separated_line(lengths , rows , color , 1));
    }
    strcat(ln[2*lines+4] , "\n");
    strcat(ln[2*lines+5] , line(len(lengths , rows) , color , 1));
    strcat(ln[2*lines+6] , "\n");
    return ln;
}

void print_Bill(char bill_ln[][300]){
    for (int i = 0; i < 2*6+7; i++) prints(bill_ln[i]);
}

float clacule(float input , float values[] , float prices[] , int nv , float ff){
    float price = 0;
    for(int i = 0 ; i < nv ; i++){
        if(input >= values[i]){
            price += values[i] * prices[i];
            input -= values[i];
        }
        else{
            price += input*prices[i];
            input = 0;
        }
    }
    if (input > 0){
        price += input * prices[nv];
    }
    return price+ff ;
}

float VAT(float vat , float amount_before_tax){
    return amount_before_tax * (vat/100);
}

char (*electricity(float input))[20]{
    float values[] = {100 , 200} , prices[] = {2,4,6};
    int nv = 2;
    float a = clacule(input , values , prices , nv , 100);
    float v = VAT(9 , a);
    char module[20] = "Electricity" , input_data[20] = "" , abt[20] = "" , vat[20] = "" , total[20] = "" ;
    sprintf(input_data , "%.2f KWh" , input);
    sprintf(abt , "%.2f" , a);
    sprintf(vat , "%.2f" , v);
    sprintf(total , "%.2f" , a+v);
    
    static char elec[5][20];

    strcpy(elec[0], module);
    strcpy(elec[1], input_data);
    strcpy(elec[2], abt);
    strcpy(elec[3], vat);
    strcpy(elec[4], total);

    return elec;
}

char (*gas(float input))[20]{
    float values[] = {100 , 200} , prices[] = {1.5,3,4.5};
    int nv = 2;
    float a = clacule(input , values , prices , nv , 50);
    float v = VAT(9 , a);
    char module[20] = "Gas" , input_data[20] , abt[20] , vat[20] , total[20];
    sprintf(input_data , "%.2f m^3" , input);
    sprintf(abt , "%.2f" , a);
    sprintf(vat , "%.2f" , v);
    sprintf(total , "%.2f" , a+v);
    
    static char GAS[5][20];

    strcpy(GAS[0], module);
    strcpy(GAS[1], input_data);
    strcpy(GAS[2], abt);
    strcpy(GAS[3], vat);
    strcpy(GAS[4], total);

    return GAS;
}

char (*Water(float input))[20]{
    float values[] = {20 , 20} , prices[] = {6,20,40};
    int nv = 2;
    float a = clacule(input , values , prices , nv , 0);
    a += VAT(10 , a);
    a+= 100 ;
    float v = VAT(9 , a);
    char module[20] = "Water" , input_data[20] , abt[20] , vat[20] , total[20];
    sprintf(input_data , "%.2f m^3" , input);
    sprintf(abt , "%.2f" , a);
    sprintf(vat , "%.2f" , v);
    sprintf(total , "%.2f" , a+v);
    
    static char water[5][20];

    strcpy(water[0], module);
    strcpy(water[1], input_data);
    strcpy(water[2], abt);
    strcpy(water[3], vat);
    strcpy(water[4], total);

    return water;
}

char (*telephone(float input))[20]{
    float a=0;
    if(input == 0){
        a = 0;
    }
    else if (input <= 100){
        a = 600;
    }
    else if (input > 100) {
        a = 600 + (input-100)*3 ;
    }
    float v = VAT(19 , a);
    char module[20] = "Telephone" , input_data[20] , abt[20] , vat[20] , total[20];
    sprintf(input_data , "%.2f minute" , input);
    sprintf(abt , "%.2f" , a);
    sprintf(vat , "%.2f" , v);
    sprintf(total , "%.2f" , a+v);
    
    static char tlphn[5][20];

    strcpy(tlphn[0], module);
    strcpy(tlphn[1], input_data);
    strcpy(tlphn[2], abt);
    strcpy(tlphn[3], vat);
    strcpy(tlphn[4], total);

    return tlphn;
}

char (*Internet(float input))[20]{
    float a=0;
    if(input == 4){
        a = 1000;
    }
    else if(input == 8){
        a = 1500;
    }
    else if(input == 20){
        a = 2500;
    }
    float v = VAT(19 , a);
    char module[20] = "Internet" , input_data[20] , abt[20] , vat[20] , total[20];
    sprintf(input_data , "%.2f Mbps" , input);
    sprintf(abt , "%.2f" , a);
    sprintf(vat , "%.2f" , v);
    sprintf(total , "%.2f" , a+v);
    
    static char internet[5][20];

    strcpy(internet[0], module);
    strcpy(internet[1], input_data);
    strcpy(internet[2], abt);
    strcpy(internet[3], vat);
    strcpy(internet[4], total);

    return internet;
}

char* totaL(char el[] , char wtr[] , char intrnt[] , char tlphn[] , char gs[]){
    static char reslt[20];
    sprintf(reslt , "%.2f DA" , atof(el) +atof(wtr) +atof(gs) +atof(tlphn) +atof(intrnt));
    return reslt;
}

#endif