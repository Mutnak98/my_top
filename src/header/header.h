/*
** EPITECH PROJECT, 2025
** my_top header
** File description:
** my_top header
*/

#ifndef MY_TOP_HEADER_
    #define MY_TOP_HEADER_
    #include <time.h>
    #include <dirent.h>

    #define LOADAVG(global, i) global->header.load_avg[i]
    #define COMP_MEM(i, line) strncmp(MEM_INFO[i], line, MEM_FIELD[i])
    #define COMP_SWAP(i, line) strncmp(SWAP_INFO[i], line, SWAP_FIELD[i])

typedef struct global global_t;

typedef struct header_data
{
    char *current_time;
    char *boot_time;
    int active_user;
    double load_avg[6];
    int tasks[5];
    double mem_mega[4];
    double mem[4];
    double swap[4];
    double cpu_stat_before[8];
    double cpu_stat[8];
} header_data_t;

static char const *const MEM_INFO[] =
{
    "Buffers:",
    "Cached:",
    "SReclaimable:",
    NULL
};

static int const MEM_FIELD[] =
{
    8,
    7,
    13,
};

static char const *const SWAP_INFO[] =
{
    "MemAvailable:",
    "SwapTotal:",
    "SwapFree:",
    NULL
};

static int const SWAP_FIELD[] =
{
    13,
    10,
    9,
};

typedef enum octet {
    KILO,
    MEGA,
    GIGA,
    TERA,
    PETA,
    EXA
} octet_t;

static const char oct_str[] = {
    'K',
    'M',
    'G',
    'T',
    'P',
    'E'
};

// HEADER
void top_header(global_t *global);

void update_units(double val[], octet_t oct);

// GETTER
void get_header_data(header_data_t *header, octet_t oct);

char *get_current_time(void);
char *get_boot_time(void);
int get_active_user(void);
bool get_load_avg(double loadavg[]);
void get_tasks(int tasks[]);

void get_mem_info(header_data_t *header, octet_t oct);
void get_swap_info(double swap[], octet_t oct);
void get_cpu_stat(double cpu_stat[8], double cpu_stat_before[8]);

#endif
