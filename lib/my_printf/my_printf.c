/*
** EPITECH PROJECT, 2025
** my_printf.c
** File description:
** my_printf.c
*/

#include "my_printf.h"
#include "my_lib.h"

static void handle_spec(mpf_t *mpf, int *total, int *i, int *fb)
{
    if (!mpf->specifier || !mpf->specifier->callback) {
        *total += my_putchar('%');
        *i = *fb;
    } else
        *total += mpf->specifier->callback(mpf);
}

int my_printf(const char *restrict format, ...)
{
    va_list ap;
    mpf_t mpf;
    int flashback = 0;
    int total = 0;

    if (!format)
        return -1;
    va_start(ap, format);
    for (int i = 0; format[i]; i++) {
        if (format[i] != '%') {
            total += my_putchar(format[i]);
            continue;
        }
        flashback = i;
        mpf = mpf_parse(format, &i, &ap, &total);
        handle_spec(&mpf, &total, &i, &flashback);
    }
    va_end(ap);
    return total;
}
