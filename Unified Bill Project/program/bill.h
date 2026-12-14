/* bill.h - tariffs, bill structure and the functions of bill.c. */
#ifndef BILL_H_INCLUDED
#define BILL_H_INCLUDED

#include <stdio.h>

/* ---------- Tariffs, fixed fees and VAT rates (Annex A) ---------- */

/* Electricity, DA per kWh */
#define ELEC_TIER1_LIMIT    100.0
#define ELEC_TIER2_LIMIT    300.0
#define ELEC_PRICE1         2.0
#define ELEC_PRICE2         4.0
#define ELEC_PRICE3         6.0
#define ELEC_FIXED_FEE      100.0

/* Gas, DA per m3 */
#define GAS_TIER1_LIMIT     100.0
#define GAS_TIER2_LIMIT     300.0
#define GAS_PRICE1          1.5
#define GAS_PRICE2          3.0
#define GAS_PRICE3          4.5
#define GAS_FIXED_FEE       50.0

/* Water, DA per m3 */
#define WATER_TIER1_LIMIT   20.0
#define WATER_TIER2_LIMIT   40.0
#define WATER_PRICE1        6.0
#define WATER_PRICE2        20.0
#define WATER_PRICE3        40.0
#define WATER_SANITATION    0.10    /* 10 % of the consumption amount */
#define WATER_FIXED_FEE     100.0

/* Telephone */
#define PHONE_SUBSCRIPTION  600.0
#define PHONE_INCLUDED_MIN  100.0
#define PHONE_EXTRA_PRICE   3.0     /* DA per extra minute */

/* Internet packages */
#define INTERNET_4_PRICE    1000.0
#define INTERNET_8_PRICE    1500.0
#define INTERNET_20_PRICE   2500.0

/* VAT rates */
#define VAT_UTILITIES       0.09    /* electricity, gas, water */
#define VAT_TELECOM         0.19    /* telephone and internet  */

/* SERVICE_COUNT is last, so it equals the number of services */
enum service { ELECTRICITY, GAS, WATER, PHONE, SERVICE_COUNT };

/* One service of a bill */
struct ServiceLine {
    int chosen;                 /* 1 if the service is on the bill */
    double previous, current;   /* meter indexes (electricity, gas, water) */
    double consumption;         /* current - previous, or phone minutes */
    double before_tax, vat, total;
};

struct Bill {
    char name[20];
    char account[16];
    char from[11], to[11];      /* billing period, dd/mm/yy */
    int internet_mbps;          /* 0 (none), 4, 8 or 20 */
    struct ServiceLine s[SERVICE_COUNT];
    double total_before_tax, total_vat, total;
};

/* Amounts before tax */
double electricity_amount(double kwh);
double gas_amount(double m3);
double water_amount(double m3);
double phone_amount(double minutes);
double internet_amount(int mbps);

double vat_amount(double amount, double rate);

/* Fills every amount of the bill from the consumptions. */
void compute_bill(struct Bill *bill);

/* Writes the bill table to "out". Use color = 0 for text files. */
void display_bill(FILE *out, const struct Bill *bill, int color);

#endif