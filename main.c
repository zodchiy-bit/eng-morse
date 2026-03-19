#include <stdio.h>
#include <string.h>
#include <ctype.h>

void decoding(char src[],
              int len_src,
              char dest[],
              int len_dst,
              char *morse[],
              char symbols[],
              int len_symbols)
{
    char curr_elem[10] = {0};
    int curr_indx = 0;
    for (const char *p = src; *p != '\0'; ++p)
    {

        // DIVIDE ARRAY TO MORSE CODES
        if (*p != ' ')
        {
            curr_elem[curr_indx++] = *p;
            curr_elem[curr_indx] = '\0';
        }
        else
        {
            // COMPARE CURR CODE WITH MORSE AND WRITE SYMBOLS TO DEST
            for (int i = 0; i < len_symbols; ++i)
            {
                if (strcmp(curr_elem, morse[i]) == 0)
                {
                    *dest++ = symbols[i];
                    break;
                }
            }
            curr_indx = 0;
            curr_elem[0] = '\0';
        }
        src++;
        // printf("%d\n", curr_indx);
    }
    if (curr_indx > 0)
    {
        for (int i = 0; i < len_symbols; ++i)
        {
            if (strcmp(curr_elem, morse[i]) == 0)
            {
                *dest++ = symbols[i];
                break;
            }
        }
    }
    *dest = '\0';
}

void encoding(char src[],
              int len_src,
              char dest[],
              int len_dst,
              char *morse[],
              char symbols[],
              int len_symbols)
{
    while (*src != '\0')
    {
        int curr_indx = 0;
        // FIND ELEM FROM SRC IN SYMBOLS
        for (int i = 0; i < len_symbols; ++i)
        {
            if ((toupper(*src)) == symbols[i])
            {
                curr_indx = i;
                // printf("CURR INDEX - %d\n", curr_indx);
                // printf("CHAR - %c SYMB - %c\n", toupper(*src), symbols[curr_indx]);
            }
        }

        // WRITE MORSE CODE TO DEST
        // printf("CURR INDEX - %d\n", curr_indx);
        strcat(dest, morse[curr_indx]);
        strcat(dest, " ");
        src++;
    }
}

int main(void)
{
    char str[100] = {0};
    fgets(str, sizeof(str) - 1, stdin);
    char *ptr_n = strrchr(str, '\n');
    if (ptr_n != NULL)
        *ptr_n = '\0';

    // здесь продолжайте функцию main

    char symbols[] = "AJS2BKT3CLU4DMV5ENW6FOX7GPY8HQZ9IR10 ";

    char *morse[] = {".-", ".---", "...", "..---", "-...", "-.-", "-",
                     "...--", "-.-.", ".-..", "..-", "....-", "-..", "--",
                     "...-", ".....", ".", "-.", ".--", "-....", "..-.",
                     "---", "-..-", "--...", "--.", ".--.", "-.--",
                     "---..", "....", "--.-", "--..", "----.", "..", ".-.",
                     ".----", "-----", "-...-"};

    char str2[100] = {0};
    encoding(str, strlen(str), str2, 100, morse, symbols, strlen(symbols));
    puts(str2);
    decoding(str, strlen(str), str2, 100, morse, symbols, strlen(symbols));
    puts(str2);
    return 0;
}