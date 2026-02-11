/*
** EPITECH PROJECT, 2025
** my_strtokn.c
** File description:
** my_strtokn.c
*/

#include "my_lib.h"

int is_in_delim(char c, char const *delim)
{
    for (int i = 0; delim[i] != '\0'; i++)
        if (c == delim[i])
            return 1;
    return 0;
}

char *put_word(char **dest, char const *line, char const *delim, int n)
{
    int pos = -1;
    int len = 0;
    int in_delim = 1;
    int is_delim;

    for (int i = 0; line[i] != '\0'; i++) {
        is_delim = is_in_delim(line[i], delim);
        if (n == pos && is_delim)
            return my_strndup(line + i - len, len);
        if (is_delim) {
            in_delim = 1;
            continue;
        }
        if (in_delim)
            pos++;
        if (n == pos)
            len++;
        in_delim = 0;
    }
    return NULL;
}

int my_strtokn(char **dest, char const *line, char const *delim, int n)
{
    if (*dest)
        my_free((void **)dest);
    *dest = put_word(dest, line, delim, n);
    if (*dest == NULL)
        return 0;
    return 1;
}
