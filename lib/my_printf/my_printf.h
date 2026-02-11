/*
** EPITECH PROJECT, 2025
** my_printf.h
** File description:
** my_printf.h
*/

#ifndef MY_PRINTF_B41B525D_8818_4236_AC9C_C9571F2D1D74
    #define MY_PRINTF_B41B525D_8818_4236_AC9C_C9571F2D1D74

    #include <stdarg.h>
    #include <stdio.h>
    #include <stdint.h>
    #include <unistd.h>
    #include <stddef.h>
    #include <limits.h>

typedef struct mpf_s mpf_t;
typedef enum flag_e flag_t;
typedef enum modifier_e modifier_t;
typedef struct specifier_s specifier_t;

    #define RAW mpf->specifier->raw

enum flag_e {
    FLAG_NONE = -1,
    FLAG_HASHTAG = (1 << 0),
    FLAG_ZERO = (1 << 1),
    FLAG_MINUS = (1 << 2),
    FLAG_SPACE = (1 << 3),
    FLAG_PLUS = (1 << 4),
};

enum modifier_e {
    MODIFIER_NONE = -1,
    MODIFIER_HH,
    MODIFIER_LL,
    MODIFIER_L,
    MODIFIER_H,
    MODIFIER_J,
    MODIFIER_Z,
    MODIFIER_T,
    MODIFIER_LCAP,
};

struct specifier_s {
    char raw;
    int(*callback)(mpf_t *);
};

struct mpf_s {
    va_list *ap;
    int flags;
    int width;
    int precision;
    modifier_t modifier;
    const specifier_t *specifier;
    int n;
    int *total;
};

typedef union ldb {
    long double ld;
    struct {
        unsigned long mantissa : 64;
        unsigned int exponent : 15;
        unsigned int sign : 1;
    };
} ldb_t;

// my_printf_parser.c
mpf_t mpf_parse(const char *restrict format, int *i, va_list *ap, int *total);

// formatters
int mpf_format_di(mpf_t *mpf);
int mpf_format_c(mpf_t *mpf);
int mpf_format_xoub(mpf_t *mpf);
int mpf_format_f(mpf_t *mpf);
int mpf_format_s(mpf_t *mpf);
int mpf_format_p(mpf_t *mpf);
int mpf_format_n(mpf_t *mpf);
int mpf_format_e(mpf_t *mpf);
int mpf_format_a(mpf_t *mpf);

// native formatters
intmax_t get_signed_arg(mpf_t *mpf);
uintmax_t get_unsigned_arg(mpf_t *mpf);
void mpf_fmt_w(mpf_t *mpf, int length, int expression);
void mpf_sign(mpf_t *mpf, intmax_t number, int expression);
int is_hexoct(mpf_t *mpf);
void mpf_usign(mpf_t *mpf, uintmax_t number, int expression);
void mpf_format_fsign(mpf_t *mpf, long double number, int expression);

static const char *const MODIFIERS[] = {
    "hh", "ll", "l", "h", "j", "z", "t", "L", NULL
};

static const specifier_t SPECIFIERS[] = {
    // ✅ béton armé
    {'d', &mpf_format_di},
    {'i', &mpf_format_di},
    {'%', &mpf_format_c},
    {'o', &mpf_format_xoub},
    {'x', &mpf_format_xoub},
    {'X', &mpf_format_xoub},
    {'b', &mpf_format_xoub},
    {'u', &mpf_format_xoub},
    {'c', &mpf_format_c},
    {'s', &mpf_format_s},
    {'p', &mpf_format_p},
    {'n', &mpf_format_n},
    {'f', &mpf_format_f},
    {'F', &mpf_format_f},
    {'e', &mpf_format_e},
    {'E', &mpf_format_e},
    {'\0', NULL},
};

#endif // MY_PRINTF_B41B525D_8818_4236_AC9C_C9571F2D1D74
