/*
** EPITECH PROJECT, 2025
** my_printf_parser.c
** File description:
** my_printf_parser.c
*/

#include "my_printf.h"
#include "my_lib.h"

static flag_t mpf_parse_flag(char c)
{
    if (c == '#')
        return FLAG_HASHTAG;
    if (c == '0')
        return FLAG_ZERO;
    if (c == '-')
        return FLAG_MINUS;
    if (c == ' ')
        return FLAG_SPACE;
    if (c == '+')
        return FLAG_PLUS;
    return FLAG_NONE;
}

static void mpf_parse_flags(mpf_t *mpf, const char *restrict format, int *i)
{
    flag_t flag = FLAG_NONE;

    mpf->flags = 0;
    while (format[*i]) {
        flag = mpf_parse_flag(format[*i]);
        if (flag == FLAG_NONE)
            break;
        mpf->flags |= flag;
        ++*i;
    }
    if (mpf->flags & FLAG_MINUS)
        mpf->flags &= ~FLAG_ZERO;
    if (mpf->flags & FLAG_PLUS)
        mpf->flags &= ~FLAG_SPACE;
}

static void mpf_parse_width(mpf_t *mpf, const char *restrict format, int *i)
{
    mpf->width = -1;
    if (format[*i] == '*') {
        mpf->width = va_arg(*mpf->ap, int);
        if (mpf->width < 0) {
            mpf->width *= -1;
            mpf->flags |= FLAG_MINUS;
        }
        ++*i;
    } else if (my_isdigit(format[*i])) {
        mpf->width = my_atoi_pf(&format[*i], i);
    }
}

static void mpf_parse_precision(mpf_t *mpf, const char *restrict format, int *i)
{
    mpf->precision = -1;
    if (format[*i] != '.')
        return;
    ++*i;
    mpf->precision = 0;
    if (format[*i] == '*') {
        mpf->precision = va_arg(*mpf->ap, int);
        ++*i;
    } else if (my_isdigit(format[*i]))
        mpf->precision = my_atoi_pf(&format[*i], i);
    if (mpf->precision < 0)
        mpf->precision = -1;
}

static void mpf_parse_modifier(mpf_t *mpf, const char *restrict format, int *i)
{
    int length = 0;

    mpf->modifier = MODIFIER_NONE;
    for (int m = 0; MODIFIERS[m]; m++) {
        length = my_strlen(MODIFIERS[m]);
        if (!my_strncmp(&format[*i], MODIFIERS[m], length)) {
            mpf->modifier = (modifier_t)m;
            *i += length;
            break;
        }
    }
}

static void mpf_parse_specifier(mpf_t *mpf, const char *restrict format, int *i)
{
    mpf->specifier = NULL;
    for (int s = 0; SPECIFIERS[s].raw; s++) {
        if (SPECIFIERS[s].raw == format[*i]) {
            mpf->specifier = &SPECIFIERS[s];
            break;
        }
    }
}

intmax_t get_signed_arg(mpf_t *mpf)
{
    if (mpf->modifier == MODIFIER_HH)
        return (intmax_t)(signed char)va_arg(*mpf->ap, int);
    if (mpf->modifier == MODIFIER_LL || mpf->modifier == MODIFIER_LCAP)
        return (intmax_t)va_arg(*mpf->ap, long long);
    if (mpf->modifier == MODIFIER_L)
        return (intmax_t)va_arg(*mpf->ap, long);
    if (mpf->modifier == MODIFIER_H)
        return (intmax_t)(short)va_arg(*mpf->ap, int);
    if (mpf->modifier == MODIFIER_J)
        return va_arg(*mpf->ap, intmax_t);
    if (mpf->modifier == MODIFIER_Z)
        return (intmax_t)va_arg(*mpf->ap, ssize_t);
    if (mpf->modifier == MODIFIER_T)
        return (intmax_t)va_arg(*mpf->ap, ptrdiff_t);
    return (intmax_t)va_arg(*mpf->ap, int);
}

uintmax_t get_unsigned_arg(mpf_t *mpf)
{
    if (mpf->modifier == MODIFIER_HH)
        return (uintmax_t)(unsigned char)va_arg(*mpf->ap, unsigned int);
    if (mpf->modifier == MODIFIER_LL)
        return (uintmax_t)va_arg(*mpf->ap, unsigned long long);
    if (mpf->modifier == MODIFIER_L)
        return (uintmax_t)va_arg(*mpf->ap, unsigned long);
    if (mpf->modifier == MODIFIER_H)
        return (uintmax_t)(unsigned short)va_arg(*mpf->ap, unsigned int);
    if (mpf->modifier == MODIFIER_J)
        return va_arg(*mpf->ap, uintmax_t);
    if (mpf->modifier == MODIFIER_Z)
        return (uintmax_t)va_arg(*mpf->ap, size_t);
    if (mpf->modifier == MODIFIER_T)
        return (uintmax_t)va_arg(*mpf->ap, ptrdiff_t);
    if (mpf->modifier == MODIFIER_LCAP)
        return (uintmax_t)va_arg(*mpf->ap, long double);
    return (uintmax_t)va_arg(*mpf->ap, unsigned int);
}

mpf_t mpf_parse(const char *restrict format, int *i, va_list *ap, int *total)
{
    mpf_t mpf;

    mpf.n = 0;
    mpf.ap = ap;
    mpf.total = total;
    ++*i;
    mpf_parse_flags(&mpf, format, i);
    mpf_parse_width(&mpf, format, i);
    mpf_parse_precision(&mpf, format, i);
    mpf_parse_modifier(&mpf, format, i);
    mpf_parse_specifier(&mpf, format, i);
    return mpf;
}
