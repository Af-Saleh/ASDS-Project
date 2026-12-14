/* UI.h - console interface: boxes, menus and input fields. */
#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED

#include <conio.h>      /* getch() */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ANSI codes for colors and bold text */
#define reset   "\033[0m"
#define bold    "\033[1m"
#define white   "\033[37m"
#define red     "\033[31m"
#define green   "\033[32m"
#define yellow  "\033[33m"
#define blue    "\033[34m"

/* Key codes returned by getch() */
#define KEY_BACKSPACE   8
#define KEY_ENTER       13
#define KEY_ESC         27
#define KEY_ARROW       224     /* sent before the code of an arrow key */
#define KEY_UP          72
#define KEY_DOWN        80

/* Characters accepted by the input fields */
#define DIGITS          "0123456789"
#define LETTERS         "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz "
#define NUMBER_CHARS    DIGITS ".-"
#define DATE_CHARS      DIGITS "/"

void clear_page(void)
{
    system("cls");
}

/* Horizontal border: +-----+ */
void draw_line(int width)
{
    printf(bold white "+");
    for (int i = 0; i < width; i++) putchar('-');
    printf("+" reset "\n");
}

/* One boxed line with the text centered: |   text   | */
void draw_row(int width, const char *text, const char *color)
{
    int left = (width - (int)strlen(text)) / 2;
    int right = width - (int)strlen(text) - left;

    printf(bold white "|" reset);
    printf("%*s" bold "%s%s" reset "%*s", left, "", color, text, right, "");
    printf(bold white "|" reset "\n");
}

/* A title between two borders. The box is left open for the lines that follow. */
void draw_title(int width, const char *title, const char *color)
{
    draw_line(width);
    draw_row(width, title, color);
    draw_line(width);
}

/* Shows a menu and returns the index of the chosen item.
   "start" is the item the cursor is on when the menu opens. */
int menu(int start, int width, const char *title, const char *items[],
         const char *colors[], int total, const char *title_color)
{
    int selected = start;

    while (1) {
        clear_page();
        draw_title(width, title, title_color);
        for (int i = 0; i < total; i++) {
            if (i == selected) {
                char marked[200];
                snprintf(marked, sizeof marked, "> %s", items[i]);
                draw_row(width, marked, colors[i]);
            } else {
                draw_row(width, items[i], white);
            }
        }
        draw_line(width);

        /* wait for a key that changes something */
        while (1) {
            int key = getch();

            if (key == KEY_ENTER || key == ' ') return selected;
            if (key != KEY_ARROW) continue;

            key = getch();
            if (key == KEY_DOWN) {
                selected = (selected + 1) % total;
                break;
            }
            if (key == KEY_UP) {
                selected = (selected + total - 1) % total;
                break;
            }
        }
    }
}

/* Shows a question and lets the user type an answer made of "allowed"
   characters. Returns the text, or NULL if ESC is pressed.
   The text is overwritten by the next call. */
char *input(int width, const char *question, const char *allowed)
{
    static char text[200];
    int length = 0;
    text[0] = '\0';

    while (1) {
        clear_page();
        draw_title(width, question, green);
        draw_row(width, text, white);
        draw_line(width);
        printf("\n" bold "Click ESCAPE/ECHAP for exit" reset "\n");

        /* wait for a key that changes the screen */
        while (1) {
            int key = getch();

            if (key == KEY_ESC) return NULL;
            if (key == KEY_ENTER) return text;

            if (key == KEY_ARROW) {
                getch();                /* arrows are ignored */
            } else if (key == KEY_BACKSPACE && length > 0) {
                text[--length] = '\0';
                break;
            } else if (key != '\0' && strchr(allowed, key) && length < width - 2) {
                text[length++] = key;
                text[length] = '\0';
                break;
            }
        }
    }
}

#endif
