/*
** EPITECH PROJECT, 2025
** nbr len
** File description:
** nbr len
*/

int my_nbrlen(double n)
{
    int len = 0;
    long ln = (long)n;

    while (ln > 0) {
        ln /= 10;
        len++;
    }
    return len;
}

int my_strnbrlen(char *strnbr)
{
    int i = 0;

    while (strnbr[i] && strnbr[i] >= '0' && strnbr[i] <= '9')
        i++;
    return i;
}
