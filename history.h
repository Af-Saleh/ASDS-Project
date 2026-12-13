#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define BILL_WIDHT 300
#define BILL_LINES 17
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

char (*extract_passwords(char name[20]))[20] {
    static char arr[MAX_PASSWORDS + 1][20];   // +1 for the end marker
    int count = 0;
    arr[0][0] = '\0';

    char (*lines)[300] = load_file("users/accounts.txt");
    if (lines == NULL) return arr;            // empty list

    size_t name_len = strlen(name);

    for (int i = 0; i + 1 < BILL_LINES && lines[i][0] != '\0' && count < MAX_PASSWORDS; i++) {
        size_t len = strcspn(lines[i], "\r\n");

        if (len == name_len && strncmp(lines[i], name, len) == 0 && lines[i + 1][0] != '\0') {
            int pass_len = (int)strcspn(lines[i + 1], "\r\n");
            snprintf(arr[count], sizeof arr[count], "%.*s", pass_len, lines[i + 1]);
            count++;
            i++;    // skip the password line
        }
    }
    arr[count][0] = '\0';

    return arr;
}