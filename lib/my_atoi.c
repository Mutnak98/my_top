/*
** EPITECH PROJECT, 2025
** my_atoi.c
** File description:
** my_atoi.c
*/

#include "my_lib.h"

static int parse_digits(const char **nptr, int *nlen)
{
    int result = 0;
    int digit = 0;

    while (**nptr >= '0' && **nptr <= '9') {
        digit = **nptr - '0';
        if (result > (INT_MAX - digit) / 10)
            return 0;
        result = result * 10 + digit;
        (*nptr)++;
        if (nlen)
            ++*nlen;
    }
    return result;
}

static void skip_useless_part(const char *nptr, int *sign)
{
    while (my_isspace(*nptr))
        nptr++;
    while (*nptr == '+' || *nptr == '-') {
        if (*nptr == '-')
            (*sign) = -(*sign);
        nptr++;
    }
}

int my_atoi_pf(const char *nptr, int *nlen)
{
    int result = 0;
    int sign = 1;
    int digit = 0;

    skip_useless_part(nptr, &sign);
    result = parse_digits(&nptr, nlen);
    return result * sign;
}

int my_atoi(const char *nptr)
{
    int result = 0;
    int sign = 1;
    int digit = 0;

    skip_useless_part(nptr, &sign);
    result = parse_digits(&nptr, NULL);
    return result * sign;
}
