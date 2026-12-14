#ifndef UI_H_INCLUDED
#define UI_H_INCLUDED
#define reset   "\033[0m"
#define bold    "\033[1m"
#define white   "\033[37m"
#include <conio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

// clear terminal to display new page
void clear_page(){
    system("cls");
}

void prints(char ln[]){
    printf("%s" , ln);
}

// display bold/no-bold and colored characters like - + |
char* alone_colored_char(char character , char color[] , int BOLD){
    static char c[20];
    c[0] = '\0';
    if (BOLD) strcat(c , bold);
    strcat(c , color);
    char cc[2] = "";
    sprintf(cc , "%c" , character);
    strcat(c , cc);
    strcat(c , reset);
    return c;
}

char* chained_colored_char(char character , char color[] , int BOLD){
    static char c[20];
    c[0] = '\0';
    if (BOLD) strcat(c , bold);
    strcat(c , color);
    char cc[2] = "";
    sprintf(cc , "%c" , character);
    strcat(c , cc);
    return c;
}

// display bold/no-bold and colored words/sentences
char* colored_word(char word[] , char color[] , int BOLD){
    static char c[200];
    c[0] = '\0';
    if (BOLD) strcat(c , bold);
    strcat(c , color);
    strcat(c , word);
    strcat(c , reset);
    return c;
}

// draw a length-char line
char* line(int length , char color[] , int Bold){
    static char ln[200];
    ln[0] = '\0';
    strcat(ln , chained_colored_char('+' , color , Bold));
    for (int i = 0; i < length ; i++) strcat(ln , "-");
    strcat(ln , "+");
    strcat(ln , reset);
    strcat(ln , "\n");
    return ln;
}

//center words between | |
char* cntr(int length , char word[] , char wclr[] , char pclr[] , int wb , int pb){
    int l = (length-strlen(word))/2 , r = length - l - strlen(word); 
    static char ln[200];
    ln[0] = '\0';
    for (int i = 0; i < l ; i++) strcat(ln , " ");
    strcat(ln , colored_word(word , wclr , wb));
    for (int i = 0; i < r ; i++) strcat(ln , " ");
    strcat(ln , alone_colored_char('|' , pclr , pb));
    return ln;
}

// draw table separated lines
char* separated_line(int lengths[] , int total , char color[] , int Bold){
    static char ln[200];
    ln[0] = '\0';
    strcat(ln , chained_colored_char('+' , color , Bold));
    for (int i = 0; i < total; i++)
    {
        for (int j = 0; j < lengths[i] ; j++) strcat(ln , "-");
        strcat(ln , "+");
    }
    strcat(ln , reset);
    strcat(ln , "\n");
    return ln;
}

// draw table colomns 
char* table_line(int lengths[] , int total , char elements[][20] , char* wc[] , char color[] , int Bold , int wb[]){
    static char ln[200];
    ln[0] = '\0';
    strcat(ln , alone_colored_char('|' , color, Bold));
    for (int i = 0; i < total ; i++)
    {
        strcat(ln , cntr(lengths[i] , elements[i] , wc[i] , color , wb[i] , Bold));
    }
    strcat(ln , "\n");
    return ln;
}

// display words in the center 
char* centered(int length , char word[] , char pc[] , char wc[] , int wb , int pb){
    static char ln[200];
    ln[0] = '\0';
    strcat(ln , alone_colored_char('|' , pc , pb));
    strcat(ln , cntr(length , word , wc , pc , wb , pb));
    strcat(ln , "\n");
    return ln;
}

// display menu
void menu_display(int length , int total , int slctd , char mn[] , char* elmnts[] , char* colors[] , char mc[] , char color[]){
    clear_page();
    prints(line(length , color , 1));
    prints(centered(length , mn , color , mc , 1,1));
    prints(line(length , color , 1));
    for (int i = 0; i < total ; i++)
    {
        if (i == slctd)
        {
            char ln[200] = "> ";
            strcat(ln , elmnts[i]);
            prints(centered(length , ln , color , colors[i] , 1 ,1));
            continue;
        }
        prints(centered(length , elmnts[i] , color , white , 0 ,1));
    }
    prints(line(length , color , 1));
}

int menus(int length , int total , char mn[] , char* elmnts[] , char* colors[] , char mc[] , char color[]){
    int slctd = 0 , key;
    menu_display(length , total , slctd , mn , elmnts , colors , mc , color);
    while (1)
    {
        key = getch();
        if(key == 224){
            key = getch();
            if (key == 80 || key == 72){
                if (key == 80) // down key
                {
                    slctd ++;
                    slctd %= total;
                }
                else if (key == 72) // up key
                {
                    slctd += total;
                    slctd--;
                    slctd %= total;
                }
                menu_display(length , total , slctd , mn , elmnts , colors , mc , color);
            }
        }
        else if (key == ' ' || key == 13) // space or enter
        {
            return slctd ;
        }
    }
}

void inp(int length , char q[] , char a[] , char color[] , char qc[] , char ac[]){
    clear_page();
    prints(line(length , color , 1));
    prints(centered(length , q , color , qc , 1,1));
    prints(line(length , color , 1));
    prints(centered(length , a , color , ac , 1,1));
    prints(line(length , color , 1));
    printf("\n%sClick ESCAPE/ECHAP for exit%s\n" , bold , reset);
}

int allowed_checker(char c , char allowed[] , int total){
    for (int i = 0; i < total; i++)
    {
        if (c == allowed[i]) return 1; 
    }
    return 0;
}

char* input(int length , char q[] , char color[] , char qc[] , char ac[] , char allowed[] , int total){
    static char a[200];
    int key;
    a[0] = '\0';
    inp(length , q , a , color , qc , ac);
    while (1)
    {
        key = getch();

        if (key == 27) return NULL ;
        
        if (key == 224){
            getch();
            continue;
        }
        else{
            if (allowed_checker(key , allowed , total))
            {
                char ch[2];
                sprintf(ch , "%c" , key);
                strcat(a , ch);
                inp(length , q , a , color , qc , ac);
            }
            else if (key == 8 && strlen(a) > 0){
                a[strlen(a)-1] = '\0';
                inp(length , q , a , color , qc , ac);
            }
            else if (key == 13){
                return a;
            }
        }
    } 
}

// returns numbers list
char* only_numbers(){
    static char numbers[] = "0123456789";
    return numbers;
}

// returns alphabet and space
char* only_alphabet(){
    static char alph[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz ";
    return alph;
}

// returns numbers and a dot (.)
char* float_nums(){
    static char numbers[] = "0123456789.";
    return numbers;
}

// returns date
char* date_inp(){
    static char date[] = "0123456789/";
    return date;
}


int len(int lengths[] , int total){
    int ln = total-1 ;
    for (int i = 0; i < total ; i++)
    {
        ln += lengths[i];
    }
    return ln ;
}

#endif