/*
** EPITECH PROJECT, 2025
** my_top header
** File description:
** my_top header
*/

#ifndef MY_TOP_
    #define MY_TOP_
    #include <string.h>
    #include <ncurses.h>
    #include <stdbool.h>
    #include <stdlib.h>
    #include <stdio.h>
    #include <math.h>
    #include <sys/stat.h>
    #include "header.h"
    #include "process.h"
    #include "my_lib.h"
    #include "SFML/System/Clock.h"
    #include "SFML/System/Time.h"

    #define UTMP "/var/run/utmp"
    #define PASSWD "/etc/passwd"

    #define WINDOW(global) global->setting.win
    #define YLINE(global) global->setting.y_line
    #define POS_LIST(global) global->setting.pos_list
    #define DELAY_LOOP(global) global->setting.delay

/* Structs */
typedef struct setting
{
    WINDOW *win;
    octet_t mem_units;
    octet_t mem_proc;
    sfTime time;
    sfClock *clock;
    char *user;
    long cpu_total_last;
    long cpu_total_new;
    int frame;
    int y_line;
    int pos_list;
    float delay;
    bool kill_proc;
    int size_cpid_list[2];
} setting_t;

typedef struct global
{
    header_data_t header;
    process_data_t *process;
    cpid_t *list_new;
    cpid_t *list_last;
    setting_t setting;
} global_t;

/* Function */
bool parse_arg(int ac, char **av, setting_t *setting);
bool handle_event(global_t *global);
void free_file(char *line, FILE *fp);
void fix_len(mem_val_t *val);
void round_to_settings(mem_val_t *mem, octet_t setting);
int helper(void);

void clean_global(global_t *global);
void clean_header(header_data_t *header);
void clean_process(process_data_t **proc);

void move_down(global_t *global, int n);

void kill_proc(global_t *global);
void swap_cpu_list(global_t *global);

#endif
