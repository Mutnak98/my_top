/*
** EPITECH PROJECT, 2025
** my_printf_ascii_formatter.c
** File description:
** my_printf_ascii_formatter.c
*/

#include "my_printf.h"
#include "my_lib.h"

int mpf_format_c(mpf_t *mpf)
{
    int padding = mpf->width - 1;
    char c = RAW == '%' ? '%' : (char)get_signed_arg(mpf);

    mpf->flags &= ~FLAG_ZERO;
    mpf_fmt_w(mpf, 1, !(mpf->flags & FLAG_MINUS) && RAW != '%');
    mpf->n += my_putchar(c);
    mpf_fmt_w(mpf, 1, mpf->flags & FLAG_MINUS && RAW != '%');
    return mpf->n;
}

int mpf_format_s(mpf_t *mpf)
{
    char *str = va_arg(*mpf->ap, char *);
    int len = str ? my_strlen(str) : 6;

    if (!str) {
        if (mpf->precision == -1)
            str = "(null)";
        else
            len = 0;
    }
    mpf->flags &= ~FLAG_ZERO;
    if (mpf->precision != -1 && mpf->precision <= len)
        len = mpf->precision;
    mpf_fmt_w(mpf, len, !(mpf->flags & FLAG_MINUS));
    mpf->n += (int)write(STDOUT_FILENO, str, len);
    mpf_fmt_w(mpf, len, mpf->flags & FLAG_MINUS);
    return mpf->n;
}
