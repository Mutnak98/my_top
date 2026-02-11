/*
** EPITECH PROJECT, 2025
** my_printf_native_formatter.c
** File description:
** my_printf_native_formatter.c
*/

#include "my_printf.h"
#include "my_lib.h"

void mpf_fmt_w(mpf_t *mpf, int length, int expression)
{
    int padding = mpf->width - length;

    if (!expression)
        return;
    expression = (mpf->flags & FLAG_ZERO);
    for (int i = 0; i < padding; i++)
        mpf->n += my_putchar(expression ? '0' : ' ');
}

static void base_prefixe(mpf_t *mpf)
{
    switch (mpf->specifier->raw) {
        case 'o':
            mpf->n += my_putchar('0');
            break;
        case 'x':
            mpf->n += my_putstr("0x");
            break;
        case 'X':
            mpf->n += my_putstr("0X");
            break;
        default:
            break;
    }
}

int is_hexoct(mpf_t *mpf)
{
    if (RAW == 'o' || RAW == 'x' || RAW == 'X' || RAW == 'u') {
        return 1;
    }
    return 0;
}

static void add_sign(mpf_t *mpf, int number)
{
    if (is_hexoct(mpf)) {
        if (mpf->flags & FLAG_HASHTAG && number != 0) {
            base_prefixe(mpf);
        }
    } else {
        if (mpf->flags & FLAG_PLUS)
            mpf->n += my_putchar('+');
        if (mpf->flags & FLAG_SPACE)
            mpf->n += my_putchar(' ');
    }
}

void mpf_sign(mpf_t *mpf, intmax_t number, int expression)
{
    if (!expression || mpf->specifier->raw == 'u')
        return;
    if (number >= 0)
        add_sign(mpf, number);
    else
        mpf->n += my_putchar('-');
}

void mpf_usign(mpf_t *mpf, uintmax_t number, int expression)
{
    if (!expression || mpf->specifier->raw == 'u')
        return;
    add_sign(mpf, number);
}

void mpf_format_fsign(mpf_t *mpf, long double number, int expression)
{
    ldb_t t;

    t.ld = number;
    if (!expression)
        return;
    if (t.sign)
        mpf->n += my_putchar('-');
    else
        add_sign(mpf, 0);
}
