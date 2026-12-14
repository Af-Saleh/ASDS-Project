/* history.h - accounts and bill history, stored in the "users" folder. */
#ifndef HISTORY_H_INCLUDED
#define HISTORY_H_INCLUDED

#include <stdio.h>
#include <string.h>
#include "bill.h"

/* The function that creates a folder depends on the system */
#ifdef _WIN32
#include <direct.h>
#define MAKE_DIR(path) _mkdir(path)
#else
#include <sys/stat.h>
#define MAKE_DIR(path) mkdir(path, 0755)
#endif

#define ACCOUNTS_FILE "users/accounts.txt"
#define MAX_BILLS     12        /* number of recent bills listed in the history */
#define PATH_SIZE     128

struct User {
    char name[20];
    char password[20];
};

/* Creates the folders if they do not exist yet. */
void create_folders(void)
{
    MAKE_DIR("users");
    MAKE_DIR("users/bills");
}

/* accounts.txt holds two lines per account: name, then password.
   With password == NULL, only the name is checked. */
int account_exists(const char *name, const char *password)
{
    FILE *file = fopen(ACCOUNTS_FILE, "r");
    char n[64], p[64];
    int found = 0;

    if (file == NULL) return 0;

    while (!found && fgets(n, sizeof n, file) && fgets(p, sizeof p, file)) {
        n[strcspn(n, "\r\n")] = '\0';       /* remove the end of line */
        p[strcspn(p, "\r\n")] = '\0';
        found = strcmp(n, name) == 0 &&
                (password == NULL || strcmp(p, password) == 0);
    }
    fclose(file);
    return found;
}

/* Adds an account at the end of the file. Returns 1 on success. */
int new_account(const struct User *user)
{
    FILE *file = fopen(ACCOUNTS_FILE, "a");
    if (file == NULL) return 0;

    int ok = fprintf(file, "%s\n%s\n", user->name, user->password) > 0;
    return fclose(file) == 0 && ok;
}

/* Opens the history file of a user: extension "dat" or "txt". */
FILE *open_history(const struct User *user, const char *extension, const char *mode)
{
    char path[PATH_SIZE];

    snprintf(path, sizeof path, "users/bills/%s_%s.%s",
             user->name, user->password, extension);
    return fopen(path, mode);
}

/* Saves the bill twice: a record (.dat) for the history and a readable
   copy (.txt). Returns 1 on success. */
int save_bill(const struct User *user, const struct Bill *bill)
{
    FILE *file = open_history(user, "dat", "ab");
    if (file == NULL) return 0;
    int ok = fwrite(bill, sizeof *bill, 1, file) == 1;
    if (fclose(file) != 0) ok = 0;

    file = open_history(user, "txt", "a");
    if (file == NULL) return 0;
    display_bill(file, bill, 0);
    return fclose(file) == 0 && ok;
}

/* Loads the latest bills, newest first, and returns how many were loaded.
   Only the records that are needed are read, from the end of the file. */
int load_bills(const struct User *user, struct Bill bills[MAX_BILLS])
{
    FILE *file = open_history(user, "dat", "rb");
    if (file == NULL) return 0;

    fseek(file, 0, SEEK_END);
    long stored = ftell(file) / (long)sizeof bills[0];
    int count = 0;

    while (count < MAX_BILLS && count < stored) {
        fseek(file, (stored - 1 - count) * (long)sizeof bills[0], SEEK_SET);
        if (fread(&bills[count], sizeof bills[0], 1, file) != 1) break;
        count++;
    }
    fclose(file);
    return count;
}

#endif
