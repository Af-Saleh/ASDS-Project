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



int main(){
    // char *dates[] = {
    //     "01/01/2026",
    //     "31/01/2026",
    //     "32/01/2026",
    //     "28/02/2026",
    //     "29/02/2026",
    //     "29/02/2028",
    //     "30/02/2028",
    //     "30/04/2026",
    //     "31/04/2026",
    //     "31/08/2026",
    //     "31/09/2026",
    //     "31/12/2026"
    // };

    // int count = sizeof(dates) / sizeof(dates[0]);

    // for (int i = 0; i < count; i++) {
    //     printf("%s: %s\n",
    //         dates[i],
    //         valid_date(dates[i]) ? "valid" : "invalid");
    // }
    return 0;
}