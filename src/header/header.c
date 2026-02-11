/*
** EPITECH PROJECT, 2025
** main top header
** File description:
** main top header
*/

#include "my_top.h"

void get_header_data(header_data_t *header, octet_t oct)
{
    header->current_time = get_current_time();
    header->boot_time = get_boot_time();
    header->active_user = get_active_user();
    get_load_avg(header->load_avg);
    get_tasks(header->tasks);
    get_mem_info(header, oct);
    get_swap_info(header->swap, oct);
    get_cpu_stat(header->cpu_stat, header->cpu_stat_before);
}

static void display_main_information(global_t *global)
{
    wprintw(WINDOW(global), "my_top - %s", global->header.current_time);
    wprintw(WINDOW(global), " %s ", global->header.boot_time);
    wprintw(WINDOW(global), " %d user%s, ", global->header.active_user,
        global->header.active_user > 1 ? "s" : "");
    wprintw(WINDOW(global), " load average: %.2f, %.2f, %.2f",
        LOADAVG(global, 0), LOADAVG(global, 1), LOADAVG(global, 2));
    move_down(global, 1);
    wprintw(WINDOW(global), "Tasks: %3d total, ", global->header.tasks[0]);
    wprintw(WINDOW(global), "%3d running, ", global->header.tasks[1]);
    wprintw(WINDOW(global), "%3d sleeping, ", global->header.tasks[2]);
    wprintw(WINDOW(global), "%3d stopped, ", global->header.tasks[3]);
    wprintw(WINDOW(global), "%3d zombie", global->header.tasks[4]);
}

static void display_depend_on_unit(global_t *global)
{
    int round_up = global->setting.mem_units != KILO;

    wprintw(WINDOW(global),
        "%ciB Mem : %8.*f total, %8.*f free, %8.*f used, %8.*f buff/cache",
        oct_str[global->setting.mem_units], round_up,
        global->header.mem[0], round_up, global->header.mem[1],
        round_up, global->header.mem[2], round_up, global->header.mem[3]);
    move_down(global, 1);
    wprintw(WINDOW(global),
        "%ciB Swap: %8.*f total, %8.*f free, %8.*f used. %8.*f avail Mem",
        oct_str[global->setting.mem_units], round_up,
        global->header.swap[1], round_up, global->header.swap[2],
        round_up, global->header.swap[3], round_up, global->header.swap[0]);
}

static void display_technical_information(global_t *global)
{
    move_down(global, 1);
    wprintw(WINDOW(global),
        "%%Cpu(s): %4.1f us, %4.1f sy, %4.1f ni, %4.1f id, ",
        global->header.cpu_stat[0], global->header.cpu_stat[2],
        global->header.cpu_stat[1], global->header.cpu_stat[3]);
    wprintw(WINDOW(global), "%4.1f wa, %4.1f hi, %4.1f si, %4.1f st",
        global->header.cpu_stat[4], global->header.cpu_stat[5],
        global->header.cpu_stat[6], global->header.cpu_stat[7]);
    move_down(global, 1);
    display_depend_on_unit(global);
}

static void display_header_data(global_t *global)
{
    display_main_information(global);
    display_technical_information(global);
}

void top_header(global_t *global)
{
    global->setting.frame -= 1;
    clean_header(&global->header);
    get_header_data(&global->header, global->setting.mem_units);
    display_header_data(global);
}
