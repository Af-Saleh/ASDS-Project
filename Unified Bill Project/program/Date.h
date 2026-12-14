/* Date.h - checking and comparing dates written dd/mm/yy. */
#ifndef DATE_H_INCLUDED
#define DATE_H_INCLUDED

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/* Returns 1 if the text has exactly the shape dd/mm/yy. */
int date_format(const char *date)
{
    if (strlen(date) != 8) return 0;

    for (int i = 0; i < 8; i++) {
        if (i == 2 || i == 5) {
            if (date[i] != '/') return 0;
        } else if (!isdigit((unsigned char)date[i])) {
            return 0;
        }
    }
    return 1;
}

/* The three parts of a date that has the right format.
   atoi() stops at the '/', so no copy is needed. */
int day_of(const char *date)   { return atoi(date); }
int month_of(const char *date) { return atoi(date + 3); }
int year_of(const char *date)  { return 2000 + atoi(date + 6); }   /* 26 -> 2026 */

int leap_year(int year)
{
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}

/* Returns 1 if the day exists. The format and month must be checked first. */
int valid_day(const char *date)
{
    static const int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int day = day_of(date), month = month_of(date);
    int last = days[month - 1];

    if (month == 2 && leap_year(year_of(date))) last = 29;
    return day >= 1 && day <= last;
}

/* Negative if a is before b, 0 if equal, positive if a is after b. */
int compare_dates(const char *a, const char *b)
{
    if (year_of(a) != year_of(b))   return year_of(a) - year_of(b);
    if (month_of(a) != month_of(b)) return month_of(a) - month_of(b);
    return day_of(a) - day_of(b);
}

#endif