#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BILL_WIDHT 300
#define BILL_LINES 19
#define MAX_BILLS 12
#define MAX_PASSWORDS BILL_LINES/2

struct User{
    char name[20];
    char password[20];
    char last_date[20];
    float last_amount[30];
};

char (*load_file(char path[]))[300]{
    static char array[BILL_LINES*MAX_BILLS][BILL_WIDHT];

    FILE *f = fopen(path, "r");

    int i = 0;
    while (i < BILL_LINES && fgets(array[i], BILL_LINES, f) != NULL) {
        i++;
    }

    fclose(f);
    return array;
}

void save_file(char path[100], char file[BILL_LINES*MAX_BILLS][BILL_WIDHT]){
    FILE *f = fopen(path, "a");

    for (int i = 0; i < BILL_LINES; i++) {
        for (int j = 0; j < BILL_WIDHT && file[i][j] != '\0' && file[i][j] != '\n'; j++) {
            unsigned char c = file[i][j];
            fputc(isprint(c) ? c : ' ', f);
        }
        fputc('\n', f);
    }

    fclose(f);
}

void save_bill(struct User user, char bill[BILL_LINES*MAX_BILLS][BILL_WIDHT]){
    char path[100];
    
    sprintf(path, "users/bills/%s_%s.txt", user.name, user.password);

    save_file(path, bill);
}



char (*extract_passwords(const char name[20]))[20] {
    static char arr[MAX_PASSWORDS + 1][20] = {{0}};

    for (int i = 0; i < MAX_PASSWORDS + 1; i++) {
        arr[i][0] = '\0';
    }

    char (*lines)[300] = load_file("users/accounts.txt");
    if (lines == NULL) return NULL;

    size_t name_len = strlen(name);
    int count = 0;

    for (int i = 0;
         i + 1 < BILL_LINES && lines[i][0] != '\0' && count < MAX_PASSWORDS;
         i++) {

        size_t len = strcspn(lines[i], "\r\n");

        if (len == name_len &&
            strncmp(lines[i], name, len) == 0 &&
            lines[i + 1][0] != '\0') {

            size_t pass_len = strcspn(lines[i + 1], "\r\n");

            if (pass_len < sizeof arr[count]) {
                snprintf(arr[count], sizeof arr[count],
                         "%.*s", (int)pass_len, lines[i + 1]);
                count++;
            }

            i++; /* Skip the password line. */
        }
    }

    if (count == 0) return NULL;
    arr[count][0] = '\0';
    return arr;
}

int passwords_num(const char name[20]) {
    char (*passwords)[20] = extract_passwords(name);
    if (passwords == NULL) return 0;

    int count = 0;
    while (passwords[count][0] != '\0') {
        count++;
    }

    return count;
}

#include <stdio.h>

int new_account(struct User user) {
    FILE *file = fopen("users/accounts.txt", "a");
    if (file == NULL) {
        perror("Could not open users/accounts.txt");
        return 0;
    }

    int success = fprintf(file, "%s\n%s\n", user.name, user.password) >= 0;

    if (fclose(file) != 0) {
        success = 0;
    }

    return success;
}

struct User *users(void) {
    FILE *file = fopen("users/accounts.txt", "r");
    if (file == NULL) return NULL;

    struct User *list = NULL;
    size_t count = 0;
    char name[200];
    char password[200];

    while (fgets(name, sizeof name, file) != NULL) {
        /* Each username must have a password line after it. */
        if (fgets(password, sizeof password, file) == NULL) {
            free(list);
            fclose(file);
            return NULL;
        }

        name[strcspn(name, "\r\n")] = '\0';
        password[strcspn(password, "\r\n")] = '\0';

        struct User *grown =
            realloc(list, (count + 2) * sizeof *list); /* +1 for sentinel */
        if (grown == NULL) {
            free(list);
            fclose(file);
            return NULL;
        }
        list = grown;

        strcpy(list[count].name, name);
        strcpy(list[count].password, password);
        count++;
    }

    if (ferror(file)) {
        free(list);
        fclose(file);
        return NULL;
    }

    fclose(file);

    /* Empty array terminator: list[count].name[0] == '\0'. */
    struct User *grown =
        realloc(list, (count + 1) * sizeof *list);
    if (grown == NULL) {
        free(list);
        return NULL;
    }
    list = grown;
    list[count] = (struct User){0};

    return list;
}

struct User find_user(const char *name, const char *password) {
    struct User no_match = {0};

    if (name == NULL || password == NULL) return no_match;

    struct User *list = users();
    if (list == NULL) return no_match;

    for (size_t i = 0; list[i].name[0] != '\0'; i++) {
        if (strcmp(list[i].name, name) == 0 &&
            strcmp(list[i].password, password) == 0) {
            struct User match = list[i];
            free(list);
            return match;
        }
    }

    free(list);
    return no_match;
}

void initialized(struct User usr){
    for(int i = 0 ; i < 5 ; i++){
        usr.last_amount[i] = 0;
    }
}

#include <ctype.h>
#include <string.h>

static int parse_bill_date(const char *s, int *day, int *month, int *year) {
    if (strlen(s) < 10 || s[2] != '/' || s[5] != '/') return 0;

    for (int i = 0; i < 10; i++) {
        if (i != 2 && i != 5 && !isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    *day = (s[0] - '0') * 10 + (s[1] - '0');
    *month = (s[3] - '0') * 10 + (s[4] - '0');
    *year = (s[6] - '0') * 1000 + (s[7] - '0') * 100
          + (s[8] - '0') * 10 + (s[9] - '0');

    if (*month < 1 || *month > 12 || *year < 1) return 0;

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int leap = (*year % 400 == 0) || (*year % 4 == 0 && *year % 100 != 0);
    if (*month == 2 && leap) days[1] = 29;

    return *day >= 1 && *day <= days[*month - 1];
}

char *last_billing_date(const struct User *user) {
    static char best_date[11];
    best_date[0] = '\0';

    if (user == NULL) return NULL;

    char path[512];
    int n = snprintf(path, sizeof path, "users/bills/%s_%s.txt",
                     user->name, user->password);
    if (n < 0 || (size_t)n >= sizeof path) return NULL;

    FILE *file = fopen(path, "r");
    if (file == NULL) return NULL;

    char line[512];
    int best_day = 0, best_month = 0, best_year = 0;

    while (fgets(line, sizeof line, file) != NULL) {
        char *date = strstr(line, "Date:");
        if (date == NULL) continue;

        date += strlen("Date:");
        while (*date == ' ' || *date == '\t') date++;

        int day, month, year;
        if (!parse_bill_date(date, &day, &month, &year)) continue;

        if (year > best_year ||
            (year == best_year && month > best_month) ||
            (year == best_year && month == best_month && day > best_day)) {
            best_year = year;
            best_month = month;
            best_day = day;
            memcpy(best_date, date, 10);
            best_date[10] = '\0';
        }
    }

    fclose(file);
    return best_date[0] == '\0' ? NULL : best_date;
}