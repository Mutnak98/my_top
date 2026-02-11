/*
** EPITECH PROJECT, 2025
** specifier a
** File description:
** scientific and hexadecimal format
*/

#include "my_printf.h"
#include "my_lib.h"

int mpf_format_a(mpf_t *mpf)
{
    ldb_t ld_bits;

    ld_bits.ld = (long double)va_arg(*mpf->ap, double);
    mpf->n += my_printf("0x1.");
    mpf->n += my_printf("%lx", ld_bits.mantissa << 1);
    mpf->n += my_printf("p");
    mpf->n += my_printf("%+d", ld_bits.exponent - 16383);
    return mpf->n;
}
