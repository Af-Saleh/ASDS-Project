/* FactureUnique - Multi-Utility Unified Bill Generator
   Compile with: gcc main.c bill.c -o main.exe */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "UI.h"
#include "Date.h"
#include "bill.h"
#include "history.h"

#define BOX         50          /* width of the input and message boxes */
#define MENU_BOX    51          /* width of the menus */
#define ATTEMPTS    3           /* tries allowed to log in */
#define MAX_VALUE   1000000.0   /* biggest index or number of minutes */

/* Developers of the project */
static const char *developers[] = {"Afroun Salah", "Kasmi Oussama", "Smili Ramy",
                                   "Rahal Zakaria", "Khimouzi Rayane"};

static struct User current_user;    /* the logged-in user */

/* ---------- Messages ---------- */

/* Waits until ESC is pressed. */
void wait_escape(void)
{
    printf("\nPress ESC to go back...");
    while (getch() != KEY_ESC)
        ;
}

/* Shows a boxed message. */
void message(const char *text, const char *color)
{
    clear_page();
    draw_line(BOX);
    draw_row(BOX, text, color);
    draw_line(BOX);
    wait_escape();
}

/* ---------- Reading data (each function returns 0 if ESC is pressed) ---------- */

/* Reads a text of 1 to size-1 characters. */
int read_text(const char *question, char *dest, int size, const char *allowed)
{
    while (1) {
        char *text = input(BOX, question, allowed);
        if (text == NULL) return 0;

        if (text[0] == '\0' || text[0] == ' ')
            message("This field cannot be empty", red);
        else if ((int)strlen(text) >= size)
            message("This text is too long", red);
        else {
            strcpy(dest, text);
            return 1;
        }
    }
}

/* A number is digits, optionally followed by a dot and 1 or 2 decimals. */
int is_number(const char *text)
{
    size_t i = strspn(text, DIGITS);
    if (i == 0) return 0;

    if (text[i] == '.') {
        size_t decimals = strspn(text + i + 1, DIGITS);
        if (decimals < 1 || decimals > 2) return 0;
        i += 1 + decimals;
    }
    return text[i] == '\0';
}

/* Reads a number between 0 and MAX_VALUE. */
int read_number(const char *question, double *value)
{
    while (1) {
        char *text = input(BOX, question, NUMBER_CHARS);
        if (text == NULL) return 0;

        if (text[0] == '\0')
            message("This field cannot be empty", red);
        else if (text[0] == '-')
            message("Negative values are not allowed", red);
        else if (!is_number(text))
            message("Invalid number (max 2 decimals)", red);
        else if ((*value = atof(text)) > MAX_VALUE)
            message("The maximum value is 1000000", red);
        else
            return 1;
    }
}

/* Reads a date dd/mm/yy. */
int read_date(const char *question, char dest[11])
{
    while (1) {
        char *text = input(BOX, question, DATE_CHARS);
        if (text == NULL) return 0;

        if (!date_format(text))
            message("Write the date as dd/mm/yy", red);
        else if (month_of(text) < 1 || month_of(text) > 12)
            message("The month must be from 01 to 12", red);
        else if (year_of(text) < 2026)
            message("The year must be 26 or later", red);
        else if (!valid_day(text))
            message("This day does not exist in that month", red);
        else {
            strcpy(dest, text);
            return 1;
        }
    }
}

/* ---------- Accounts ---------- */

/* Returns 1 if the user is logged in. */
int login(void)
{
    struct User user = {0};
    int i;

    /* first the name... */
    for (i = 0; i < ATTEMPTS; i++) {
        if (!read_text("Enter your name :", user.name, sizeof user.name, LETTERS))
            return 0;
        if (account_exists(user.name, NULL)) break;
        message("Unknown name", red);
    }
    if (i == ATTEMPTS) return 0;

    /* ...then the password */
    for (i = 0; i < ATTEMPTS; i++) {
        if (!read_text("Enter your password :", user.password,
                       sizeof user.password, DIGITS))
            return 0;
        if (account_exists(user.name, user.password)) {
            current_user = user;
            return 1;
        }
        message("Wrong password", red);
    }
    return 0;
}

/* Creates an account. Returns 1 if the user is logged in. */
int signin(void)
{
    struct User user = {0};

    if (!read_text("Enter your name :", user.name, sizeof user.name, LETTERS) ||
        !read_text("Enter your password :", user.password,
                   sizeof user.password, DIGITS))
        return 0;

    if (account_exists(user.name, user.password)) {
        message("This account already exists", red);
        return 0;
    }
    if (!new_account(&user)) {
        message("Could not save the account", red);
        return 0;
    }
    current_user = user;
    return 1;
}

/* ---------- New bill ---------- */

/* Check-box menu. Returns 0 if the user cancels. */
int choose_services(struct Bill *bill)
{
    static const char *names[SERVICE_COUNT] =
        {"Electricity", "Gas", "Water", "Telephone + Internet"};
    char boxes[SERVICE_COUNT][40];
    /* the services are followed by two buttons */
    const char *items[SERVICE_COUNT + 2] = {[SERVICE_COUNT] = "Continue", "Cancel"};
    const char *colors[SERVICE_COUNT + 2] = {[SERVICE_COUNT] = yellow, red};
    int cursor = 0;

    for (int i = 0; i < SERVICE_COUNT; i++) {
        items[i] = boxes[i];
        colors[i] = green;
    }

    while (1) {
        for (int i = 0; i < SERVICE_COUNT; i++)
            sprintf(boxes[i], "[%c] %s", bill->s[i].chosen ? 'x' : ' ', names[i]);

        cursor = menu(cursor, MENU_BOX, "choose the services", items, colors,
                      SERVICE_COUNT + 2, white);

        if (cursor < SERVICE_COUNT) {                   /* tick or untick */
            bill->s[cursor].chosen = !bill->s[cursor].chosen;
        } else if (cursor == SERVICE_COUNT) {           /* Continue */
            for (int i = 0; i < SERVICE_COUNT; i++)
                if (bill->s[i].chosen) return 1;
            message("Choose at least one service", red);
        } else {                                        /* Cancel */
            return 0;
        }
    }
}

/* Account number and billing period. */
int read_customer(struct Bill *bill)
{
    if (!read_text("Account number :", bill->account, sizeof bill->account, DIGITS))
        return 0;
    if (!read_date("Period start (dd/mm/yy) :", bill->from)) return 0;

    while (1) {
        if (!read_date("Period end (dd/mm/yy) :", bill->to)) return 0;
        if (compare_dates(bill->to, bill->from) > 0) return 1;
        message("The end must be after the start", red);
    }
}

/* Meter indexes: the current one must not be lower than the previous one. */
int read_indexes(const char *service, struct ServiceLine *s)
{
    char question[50];

    sprintf(question, "%s : previous index", service);
    if (!read_number(question, &s->previous)) return 0;

    sprintf(question, "%s : current index", service);
    while (1) {
        if (!read_number(question, &s->current)) return 0;
        if (s->current >= s->previous) return 1;
        message("Current index is lower than previous", red);
    }
}

/* Telephone minutes and Internet package. */
int read_phone(struct Bill *bill)
{
    static const char *packages[] =
        {"4 Mbps", "8 Mbps", "20 Mbps", "No Internet package"};
    static const char *colors[] = {green, green, green, yellow};
    static const int speeds[] = {4, 8, 20, 0};

    if (!read_number("Telephone : minutes used", &bill->s[PHONE].consumption))
        return 0;
    bill->internet_mbps = speeds[menu(0, BOX, "Internet package", packages,
                                      colors, 4, yellow)];
    return 1;
}

/* Asks for the data, then shows and saves the bill. */
void new_bill(void)
{
    static const char *meters[] = {"Electricity", "Gas", "Water"};
    struct Bill bill;

    memset(&bill, 0, sizeof bill);
    strcpy(bill.name, current_user.name);

    if (!choose_services(&bill) || !read_customer(&bill)) return;

    /* ELECTRICITY, GAS and WATER are the first values of the enum */
    for (int i = ELECTRICITY; i <= WATER; i++)
        if (bill.s[i].chosen && !read_indexes(meters[i], &bill.s[i])) return;
    if (bill.s[PHONE].chosen && !read_phone(&bill)) return;

    compute_bill(&bill);
    clear_page();
    display_bill(stdout, &bill, 1);
    puts(save_bill(&current_user, &bill) ? "Bill saved in your history."
                                         : "Warning: the bill could not be saved.");
    wait_escape();
}

/* ---------- History ---------- */

/* Menu of the saved bills; the chosen one is displayed. */
void bill_history(void)
{
    static struct Bill bills[MAX_BILLS];
    char labels[MAX_BILLS][64];
    const char *items[MAX_BILLS + 1];
    const char *colors[MAX_BILLS + 1];
    int count = load_bills(&current_user, bills);
    int choice = 0;

    if (count == 0) {
        message("No bills yet", yellow);
        return;
    }

    for (int i = 0; i < count; i++) {
        snprintf(labels[i], sizeof labels[i], "%s-%s  %.2f DA",
                 bills[i].from, bills[i].to, bills[i].total);
        items[i] = labels[i];
        colors[i] = green;
    }
    items[count] = "Back";
    colors[count] = red;

    while (1) {
        choice = menu(choice, MENU_BOX, "bill history", items, colors,
                      count + 1, white);
        if (choice == count) return;

        clear_page();
        display_bill(stdout, &bills[choice], 1);
        wait_escape();
    }
}

/* ---------- About ---------- */
void about(void)
{
    int total = sizeof developers / sizeof developers[0];

    clear_page();
    draw_title(BOX, "DEVELOPERS", yellow);
    for (int i = 0; i < total; i++)
        draw_row(BOX, developers[i], green);
    draw_line(BOX);
    wait_escape();
}

/* ---------- Main program ---------- */
int main(void)
{
    static const char *account_items[] = {"Log in", "Sign in", "Exit"};
    static const char *account_colors[] = {green, green, red};
    static const char *main_items[] = {"new bill", "bill history", "about", "Exit"};
    static const char *main_colors[] = {green, green, green, red};

    create_folders();

    /* account menu: repeated until a successful log in, or "Exit" */
    while (1) {
        int choice = menu(0, MENU_BOX, "account", account_items,
                          account_colors, 3, blue);
        if (choice == 2) break;
        if (choice == 0 ? !login() : !signin()) continue;

        /* main menu: as many bills as wanted until "Exit" */
        while ((choice = menu(0, MENU_BOX, "main menu", main_items,
                              main_colors, 4, white)) != 3) {
            if (choice == 0)      new_bill();
            else if (choice == 1) bill_history();
            else                  about();
        }
        break;
    }

    clear_page();
    draw_line(BOX);
    draw_row(BOX, "Thank You For using Our App !", red);
    draw_line(BOX);
    return 0;
}