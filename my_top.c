/*
** EPITECH PROJECT, 2025
** main file
** File description:
** The project my_top starts here
*/

#include "my_top.h"

void final_free(global_t *global)
{
    if (global->setting.user)
        free(global->setting.user);
    delwin(global->setting.win);
    sfClock_destroy(global->setting.clock);
    my_free((void **)&global->list_last);
    my_free((void **)&global->list_new);
}

void reset_ncurses(global_t *global)
{
    wclear(WINDOW(global));
    YLINE(global) = 0;
}

void initloop(global_t *global)
{
    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
    global->setting.clock = sfClock_create();
    global->setting.win = newwin(LINES, COLS, 0, 0);
    top_header(global);
    top_process(global);
    clean_global(global);
    refresh();
    wrefresh(WINDOW(global));
    reset_ncurses(global);
    top_header(global);
    top_process(global);
    clean_global(global);
    refresh();
    wrefresh(WINDOW(global));
}

void main_loop(global_t *global)
{
    initloop(global);
    sfClock_restart(global->setting.clock);
    while (global->setting.frame != 0) {
        reset_ncurses(global);
        global->setting.time = (sfClock_getElapsedTime(global->setting.clock));
        if (handle_event(global))
            break;
        if (sfTime_asMilliseconds(global->setting.time) > DELAY_LOOP(global)) {
            sfClock_restart(global->setting.clock);
            top_header(global);
            top_process(global);
            clean_global(global);
            refresh();
            wrefresh(WINDOW(global));
        }
    }
}

int main(int ac, char **av)
{
    global_t global = {0};

    global.setting.delay = 3000;
    global.setting.frame = -1;
    global.setting.mem_units = MEGA;
    global.setting.mem_proc = KILO;
    if (ac >= 2 && strcmp(av[1], "-h") == 0)
        return helper();
    if (parse_arg(ac, av, &global.setting)) {
        clean_global(&global);
        return 84;
    }
    main_loop(&global);
    endwin();
    clean_global(&global);
    final_free(&global);
    return 0;
}
