/* bill.c - computation and display of the bill. */
#include <math.h>
#include "bill.h"

/* ---------- Computation ---------- */

/* Progressive tariff: each price applies only to the units inside its tier. */
static double progressive(double used, double limit1, double limit2,
                          double price1, double price2, double price3)
{
    if (used <= limit1)
        return used * price1;
    if (used <= limit2)
        return limit1 * price1 + (used - limit1) * price2;
    return limit1 * price1 + (limit2 - limit1) * price2 + (used - limit2) * price3;
}

/* Rounds to 2 decimals so that the printed lines add up to the totals. */
static double round2(double x)
{
    return floor(x * 100.0 + 0.5) / 100.0;
}

double electricity_amount(double kwh)
{
    return progressive(kwh, ELEC_TIER1_LIMIT, ELEC_TIER2_LIMIT,
                       ELEC_PRICE1, ELEC_PRICE2, ELEC_PRICE3) + ELEC_FIXED_FEE;
}

double gas_amount(double m3)
{
    return progressive(m3, GAS_TIER1_LIMIT, GAS_TIER2_LIMIT,
                       GAS_PRICE1, GAS_PRICE2, GAS_PRICE3) + GAS_FIXED_FEE;
}

double water_amount(double m3)
{
    double used = progressive(m3, WATER_TIER1_LIMIT, WATER_TIER2_LIMIT,
                              WATER_PRICE1, WATER_PRICE2, WATER_PRICE3);

    return used * (1 + WATER_SANITATION) + WATER_FIXED_FEE;
}

double phone_amount(double minutes)
{
    double extra = minutes > PHONE_INCLUDED_MIN ? minutes - PHONE_INCLUDED_MIN : 0;

    return PHONE_SUBSCRIPTION + extra * PHONE_EXTRA_PRICE;
}

/* Returns 0 when there is no package. */
double internet_amount(int mbps)
{
    switch (mbps) {
        case 4:  return INTERNET_4_PRICE;
        case 8:  return INTERNET_8_PRICE;
        case 20: return INTERNET_20_PRICE;
        default: return 0;
    }
}

double vat_amount(double amount, double rate)
{
    return amount * rate;
}

/* Amount before tax of one service of the bill. */
static double service_amount(const struct Bill *bill, int service)
{
    double used = bill->s[service].consumption;

    switch (service) {
        case ELECTRICITY: return electricity_amount(used);
        case GAS:         return gas_amount(used);
        case WATER:       return water_amount(used);
        default:          return phone_amount(used)
                               + internet_amount(bill->internet_mbps);
    }
}

void compute_bill(struct Bill *bill)
{
    bill->total_before_tax = bill->total_vat = bill->total = 0;

    for (int i = 0; i < SERVICE_COUNT; i++) {
        struct ServiceLine *s = &bill->s[i];
        if (!s->chosen) continue;

        if (i != PHONE)     /* meters: consumption comes from the indexes */
            s->consumption = s->current - s->previous;

        double rate = (i == PHONE) ? VAT_TELECOM : VAT_UTILITIES;
        s->before_tax = round2(service_amount(bill, i));
        s->vat = round2(vat_amount(s->before_tax, rate));
        s->total = s->before_tax + s->vat;

        bill->total_before_tax += s->before_tax;
        bill->total_vat += s->vat;
        bill->total += s->total;
    }
}

/* ---------- Display (same columns as Annex B) ---------- */
#define COLUMNS 5
#define BOLD    "\033[1m"
#define RESET   "\033[0m"

static const int widths[COLUMNS] = {22, 28, 19, 15, 15};

/* Border line of the table. */
static void separator(FILE *out, int color)
{
    if (color) fputs(BOLD, out);
    for (int i = 0; i < COLUMNS; i++) {
        fputc('+', out);
        for (int j = 0; j < widths[i]; j++) fputc('-', out);
    }
    fputs("+\n", out);
    if (color) fputs(RESET, out);
}

/* One table row: text columns are left aligned, amounts are right aligned.
   "text" is the color of the cells; borders and text are bold when color is on. */
static void row(FILE *out, const char *cells[COLUMNS], const char *text, int color)
{
    const char *border = color ? BOLD : "";
    const char *end = color ? RESET : "";

    for (int i = 0; i < COLUMNS; i++) {
        fprintf(out, "%s|%s%s%s", border, end, border, color ? text : "");
        /* a negative width means "align to the left" */
        int width = widths[i] - 2;
        fprintf(out, " %*s %s", i < 2 ? -width : width, cells[i], end);
    }
    fprintf(out, "%s|%s\n", border, end);
}

/* Writes 250 as "250" and 250.5 as "250.50". */
static void quantity(char *dest, double x)
{
    sprintf(dest, x == floor(x) ? "%.0f" : "%.2f", x);
}

/* Row ending with the three amounts; "unit" is written after each of them. */
static void amount_row(FILE *out, const char *name, const char *data,
                       double before_tax, double vat, double total,
                       const char *unit, const char *text, int color)
{
    char a[32], b[32], c[32];
    sprintf(a, "%.2f%s", before_tax, unit);
    sprintf(b, "%.2f%s", vat, unit);
    sprintf(c, "%.2f%s", total, unit);

    const char *cells[COLUMNS] = {name, data, a, b, c};
    row(out, cells, text, color);
}

void display_bill(FILE *out, const struct Bill *bill, int color)
{
    static const char *names[SERVICE_COUNT] =
        {"Electricity", "Gas", "Water", "Telephone + Internet"};
    static const char *units[SERVICE_COUNT] = {"kWh", "m3", "m3", "minutes"};
    /* yellow: electricity, orange: gas, blue: water, magenta: telecom */
    static const char *colors[SERVICE_COUNT] =
        {"\033[93m", "\033[38;5;208m", "\033[94m", "\033[95m"};
    const char *header[COLUMNS] =
        {"Service", "Input data", "Amount before tax", "VAT", "Total"};

    /* customer information */
    if (color) fputs(BOLD, out);
    fprintf(out, "\n  FACTURE UNIQUE\n");
    fprintf(out, "  Customer: %s    Account: %s\n", bill->name, bill->account);
    fprintf(out, "  Billing period: %s to %s\n\n", bill->from, bill->to);
    if (color) fputs(RESET, out);

    separator(out, color);
    row(out, header, "", color);
    separator(out, color);

    /* one block for each chosen service */
    for (int i = 0; i < SERVICE_COUNT; i++) {
        const struct ServiceLine *s = &bill->s[i];
        if (!s->chosen) continue;

        char number[32], data[80];
        quantity(number, s->consumption);
        if (i == PHONE && bill->internet_mbps)
            sprintf(data, "%s %s, %d Mbps", number, units[i], bill->internet_mbps);
        else
            sprintf(data, "%s %s", number, units[i]);

        amount_row(out, names[i], data, s->before_tax, s->vat, s->total,
                   "", colors[i], color);
        separator(out, color);
    }

    amount_row(out, "TOTAL", "", bill->total_before_tax, bill->total_vat,
               bill->total, " DA", "", color);
    separator(out, color);
    fputc('\n', out);
}