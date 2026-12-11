#ifndef BILL_H_INCLUDED
#define BILL_H_INCLUDED

char (*bill(int lengths[] , char color[] , char** colors[] , int rows , int lines , char** data[] , char date[]))[300] ;

void print_Bill(char bill_ln[][300] , int lines);

float clacule(float input , float values[] , float prices[] , int nv , float ff) ;

float VAT(float vat , float amount_before_tax) ;

char (*electricity(float input))[20] ;



#endif