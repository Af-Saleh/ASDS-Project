#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int* parse_date(char date[]){
    char day[10]="" , month[10]="" , year[10]="";
    char *f_date[] = {day , month , year};
    int j = 0;
    for (int i = 0; i < strlen(date) ; i++)
    {
        if(date[i] == '/'){
            if (j==3) break ;
            j++;
            continue;
        }
        char num[2];
        sprintf(num , "%c" , date[i]);
        strcat(f_date[j] , num); 
    }
    int d = atoi(day),m = atoi(month),y = atoi(year);
    static int dt[3];
    dt[0] = d;
    dt[1] = m;
    dt[2] = y;
    return dt;
}

void print_date(int date[]){
    for (int i = 0; i < 3 ; i++)
    {
        printf("%d\n" , date[i]);
    }
}

int leap_year(int year)
{
    return (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0) ;
}

int valid_date(char date[]){
    int *d = parse_date(date);
    int days[] = {31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (d == NULL) return 0;
    if (d[0]<=0 || d[0] > 31 || d[1] <= 0 || d[1] > 12 || d[2] <= 2025) return 0;
    if (d[1] == 2){
        if (d[0] > 29) return 0;
        if(!leap_year(d[2]) && d[0] == 29) return 0;
    }
    return d[0] <= days[d[1]-1] ;
}

int compare_dates(char date1[], char date2[]) {
    if (!valid_date(date1) || !valid_date(date2)) {
        return 2;
    }

    int *d = parse_date(date1);
    int day1 = d[0], month1 = d[1], year1 = d[2];

    d = parse_date(date2);
    int day2 = d[0], month2 = d[1], year2 = d[2];

    if (year1 > year2) return 1;
    if (year1 < year2) return -1;

    if (month1 > month2) return 1;
    if (month1 < month2) return -1;

    if (day1 > day2) return 1;
    if (day1 < day2) return -1;

    return 0;
}