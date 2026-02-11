/*
** EPITECH PROJECT, 2025
** my_printf_integer_formatter.c
** File description:
** my_printf_integer_formatter.c
*/

#include "my_printf.h"
#include "my_lib.h"

static char *set_nbr_and_base(uintmax_t number, mpf_t *mpf)
{
    switch (RAW) {
        case 'b':
            return my_uimtoa(number, 2);
        case 'o':
            return my_uimtoa(number, 8);
        case 'x':
        case 'X':
            return my_uimtoa(number, 16);
        default:
            return my_uimtoa(number, 10);
    }
}

static void spacial_flags(int *one_more, uintmax_t n, mpf_t *mpf)
{
    if (!is_hexoct(mpf)) {
        if ((mpf->flags & FLAG_PLUS || mpf->flags & FLAG_SPACE) && n >= 0)
            *one_more = 1;
        if (n < 0)
            *one_more = 1;
    }
    if (mpf->flags & FLAG_HASHTAG && (RAW == 'o'))
        *one_more = 1;
    if (mpf->flags & FLAG_HASHTAG && (RAW == 'x' || RAW == 'X') && n)
        *one_more = 2;
}

static int handle_zero_prec(mpf_t *mpf, char *string)
{
    if (RAW == 'o' && (mpf->flags & FLAG_HASHTAG)) {
        mpf_fmt_w(mpf, 1, !(mpf->flags & FLAG_MINUS));
        mpf->n += my_putchar('0');
        mpf_fmt_w(mpf, 1, mpf->flags & FLAG_MINUS);
        free(string);
        return mpf->n;
    }
    mpf_fmt_w(mpf, 0, !(mpf->flags & FLAG_MINUS));
    mpf_fmt_w(mpf, 0, mpf->flags & FLAG_MINUS);
    free(string);
    return mpf->n;
}

static void print_xou(mpf_t *mpf, int pz, int om, char *s)
{
    int l = my_strlen(s);

    for (int i = 0; i < pz; i++)
        mpf->n += my_putchar('0');
    if (my_iscapital(RAW))
        mpf->n += (int)write(STDOUT_FILENO, my_strupcase(s), l);
    else
        mpf->n += (int)write(STDOUT_FILENO, s, l);
    mpf_fmt_w(mpf, l + pz + om, mpf->flags & FLAG_MINUS);
    free(s);
}

int mpf_format_xoub(mpf_t *mpf)
{
    uintmax_t number = get_unsigned_arg(mpf);
    char *string = set_nbr_and_base(number, mpf);
    int length = my_strlen(string);
    int prec_zeros = 0;
    int one_more = 0;

    if (mpf->precision == 0 && number == 0)
        return handle_zero_prec(mpf, string);
    if (mpf->precision != -1 && mpf->precision > length)
        prec_zeros = mpf->precision - length;
    if (mpf->precision > length && RAW == 'o')
        prec_zeros -= mpf->flags & FLAG_HASHTAG;
    if (!number && mpf->flags & FLAG_HASHTAG && mpf->width > 1 && RAW == 'o')
        mpf->n += my_putchar('0');
    spacial_flags(&one_more, number, mpf);
    mpf_usign(mpf, number, mpf->flags & FLAG_ZERO && mpf->precision == -1);
    mpf_fmt_w(mpf, length + prec_zeros + one_more, !(mpf->flags & FLAG_MINUS));
    mpf_usign(mpf, number, !(mpf->flags & FLAG_ZERO && mpf->precision == -1));
    print_xou(mpf, prec_zeros, one_more, string);
    return mpf->n;
}

int mpf_format_di(mpf_t *mpf)
{
    intmax_t number = get_signed_arg(mpf);
    char *string = my_imtoa(number, 10);
    int length = my_strlen(string);
    int prec_zeros = 0;
    int sign = number < 0 || mpf->flags & FLAG_PLUS || mpf->flags & FLAG_SPACE;

    if (!string)
        return 0;
    if (mpf->precision != -1 && mpf->precision > length)
        prec_zeros = mpf->precision - length;
    length = mpf->precision == 0 && number == 0 ? 0 : length;
    mpf_sign(mpf, number, mpf->flags & FLAG_ZERO && mpf->precision == -1);
    mpf_fmt_w(mpf, length + prec_zeros + sign, !(mpf->flags & FLAG_MINUS));
    mpf_sign(mpf, number, !(mpf->flags & FLAG_ZERO && mpf->precision == -1));
    for (int i = 0; i < prec_zeros; i++)
        mpf->n += my_putchar('0');
    mpf->n += (int)write(STDOUT_FILENO, string, length);
    mpf_fmt_w(mpf, length + prec_zeros + sign, mpf->flags & FLAG_MINUS);
    free(string);
    return mpf->n;
}

int mpf_format_p(mpf_t *mpf)
{
    intmax_t number = (intmax_t)va_arg(*mpf->ap, void *);
    char *string = my_imtoa(number, 16);
    int length = my_strlen(string) + 2;

    if (!string)
        return 0;
    mpf_fmt_w(mpf, number ? length : 5, !(mpf->flags & FLAG_MINUS));
    if (number) {
        mpf->n += my_putstr("0x");
        mpf->n += my_putstr(string);
    } else
        mpf->n += my_putstr("(nil)");
    mpf_fmt_w(mpf, number ? length : 5, mpf->flags & FLAG_MINUS);
    free(string);
    return mpf->n;
}

int mpf_format_n(mpf_t *mpf)
{
    int *ptr = va_arg(*mpf->ap, int *);

    if (ptr)
        *ptr = *mpf->total;
    return 0;
}
