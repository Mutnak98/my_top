/*
** EPITECH PROJECT, 2025
** my_imtoa.c
** File description:
** my_imtoa.c
*/

#include "my_lib.h"

static char *stack_to_heap_str(size_t i, char buffer[256])
{
    char *result = malloc(i + 1);

    if (!result)
        return NULL;
    for (size_t j = 0; j < i; ++j)
        result[j] = buffer[i - j - 1];
    result[i] = '\0';
    return result;
}

static char *stack_to_heap_str2(size_t i, char buffer[256])
{
    char *result = malloc(i + 1);

    if (!result)
        return NULL;
    for (size_t j = 0; j < i; ++j)
        result[j] = buffer[j];
    result[i] = '\0';
    return result;
}

char *my_imtoa(intmax_t value, int base)
{
    char buffer[256];
    size_t i = 0;
    int negative = 0;
    uintmax_t uval;

    if (base < 2 || base > 16)
        return NULL;
    if (value < 0 && base == 10) {
        negative = 1;
        uval = (uintmax_t)(-(value + 1)) + 1;
    } else
        uval = (uintmax_t)value;
    do {
        buffer[i] = "0123456789abcdef"[uval % (unsigned)base];
        ++i;
        uval /= (unsigned)base;
    } while (uval && i < sizeof(buffer));
    return stack_to_heap_str(i, buffer);
}

char *my_uimtoa(uintmax_t uval, int base)
{
    char buffer[256];
    size_t i = 0;

    if (base < 2 || base > 16)
        return NULL;
    do {
        buffer[i] = "0123456789abcdef"[uval % (unsigned)base];
        ++i;
        uval /= (unsigned)base;
    } while (uval && i < sizeof(buffer));
    return stack_to_heap_str(i, buffer);
}

char *my_imtoa_float(long double number, int length)
{
    char buffer[256];
    size_t i = 0;
    int negative = 0;
    long double uval = number;

    if (number < 0) {
        negative = 1;
        uval = (long double)-(number);
    }
    uval = uval - (uintmax_t)uval;
    for (int p = 0; p < length; ++p) {
        uval *= 10.0f;
        buffer[i] = '0' + ((int)uval % 10);
        ++i;
        uval -= (int)uval;
    }
    return stack_to_heap_str2(i, buffer);
}
