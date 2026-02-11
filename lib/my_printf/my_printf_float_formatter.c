/*
** EPITECH PROJECT, 2025
** formatter float
** File description:
** formatter float
*/

#include "my_printf.h"
#include "my_lib.h"

static void print_float(mpf_t *mpf, char *integ, char *deci, int fu)
{
    mpf->n += my_putstr(integ);
    if ((mpf->flags & FLAG_HASHTAG || mpf->precision != 0) && !fu)
        mpf->n += my_putchar('.');
    if (mpf->precision != 0) {
        mpf->n += my_putstr(deci);
    }
    free(deci);
    free(integ);
}

static void round_float(mpf_t *mpf, int n, long double *nbr)
{
    long double frac;

    (*nbr) = (*nbr) < 0 ? -(*nbr) : (*nbr);
    frac = (*nbr) - (long long)(*nbr);
    frac *= my_compute_power_rec(10, n + 1);
    if ((long long)frac % 10 >= 5)
        (*nbr) += 1.0 / my_compute_power_rec(10, n);
}

static int handle_naninf(mpf_t *mpf, long double n, char *integ, char *deci)
{
    int is_naninf = 0;
    ldb_t ldb;

    ldb.ld = n;
    if (n != n) {
        free(integ);
        integ = my_strdup((RAW == 'f' || RAW == 'e') ? "nan" : "NAN");
        deci[0] = 0;
        is_naninf = 1;
    } else if ((intmax_t)n <= LONG_MIN || (intmax_t)n >= LONG_MAX) {
        free(integ);
        integ = my_strdup((RAW == 'f' || RAW == 'e') ? "inf" : "INF");
        deci[0] = 0;
        is_naninf = 1;
    }
    return is_naninf;
}

static int calc_lens(mpf_t *mpf, long double cpy, int is_naninf, int *len)
{
    ldb_t t;
    int sign_len = 0;

    t.ld = cpy;
    if (t.sign == 1)
        sign_len = 1;
    else if (mpf->flags & FLAG_SPACE || mpf->flags & FLAG_PLUS)
        sign_len = 1;
    if (*len != 0 || mpf->flags & FLAG_HASHTAG)
        ++*len;
    if (is_naninf) {
        *len = 0;
        mpf->flags &= ~FLAG_ZERO;
    }
    return sign_len;
}

int mpf_format_f(mpf_t *mpf)
{
    long double n[2];
    int length = mpf->precision != -1 ? mpf->precision : 6;
    char *s[2];
    int is_naninf = 0;
    int sign_len = 0;

    n[0] = (long double)va_arg(*mpf->ap, double);
    n[1] = n[0];
    round_float(mpf, length, &n[0]);
    s[0] = my_imtoa_float(n[0], length);
    s[1] = my_uimtoa((uintmax_t)n[0], 10);
    is_naninf = handle_naninf(mpf, n[1], s[1], s[0]);
    sign_len = calc_lens(mpf, n[1], is_naninf, &length);
    length += my_strlen(s[1]);
    mpf_format_fsign(mpf, n[1], mpf->flags & FLAG_ZERO);
    mpf_fmt_w(mpf, length + sign_len, !(mpf->flags & FLAG_MINUS));
    mpf_format_fsign(mpf, n[1], !(mpf->flags & FLAG_ZERO));
    print_float(mpf, s[1], s[0], is_naninf);
    mpf_fmt_w(mpf, length + sign_len, mpf->flags & FLAG_MINUS);
    return mpf->n;
}

static void calculate_size(long *i, long double *n, char *sign)
{
    (*i) = 0;
    if (n[0] < 0.0)
        n[0] = -n[0];
    while (n[0] > 9.99 || n[0] < 0.999) {
        if (n[0] > 9.99) {
            n[0] /= 10.0;
            *sign = '+';
        } else {
            n[0] *= 10.0;
            *sign = '-';
        }
        (*i)++;
    }
    if (!(*sign))
        *sign = '+';
}

static void mpf_format_e_prepare(mpf_t *mpf, long double *n,
    char **s, int *length)
{
    round_float(mpf, *length, &n[0]);
    s[0] = my_imtoa_float(n[0], *length);
    s[1] = my_uimtoa((uintmax_t)n[0], 10);
}

static void format_all(mpf_t *mpf, long double n, int *length, long vl[2])
{
    if (!vl[1]) {
        *length += 2;
        *length += (vl[0] <= 99 ? 2 : my_nbrlen((int)vl[0]));
    }
    if (!n) {
        *length += 2;
    }
    mpf_format_fsign(mpf, n, mpf->flags & FLAG_ZERO);
    mpf_fmt_w(mpf, *length, !(mpf->flags & FLAG_MINUS));
    mpf_format_fsign(mpf, n, !(mpf->flags & FLAG_ZERO));
}

int mpf_format_e(mpf_t *mpf)
{
    long double n[2];
    int length = mpf->precision != -1 ? mpf->precision : 6;
    char *s[2];
    long vl[2];
    char sign = '+';

    n[0] = (long double)va_arg(*mpf->ap, double);
    n[1] = n[0];
    if (n[0] && !(n[0] != n[0]))
        if (!((intmax_t)n[0] <= LONG_MIN || (intmax_t)n[0] >= LONG_MAX))
            calculate_size(&vl[0], n, &sign);
    mpf_format_e_prepare(mpf, n, s, &length);
    vl[1] = handle_naninf(mpf, n[1], s[1], s[0]);
    length += my_strlen(s[1]) + calc_lens(mpf, n[1], vl[1], &length);
    format_all(mpf, n[1], &length, vl);
    print_float(mpf, s[1], s[0], vl[1]);
    mpf->n += !vl[1] ? my_printf("%c%c%02d", RAW, sign, vl[0]) : 0;
    mpf_fmt_w(mpf, length, mpf->flags & FLAG_MINUS);
    return mpf->n;
}
