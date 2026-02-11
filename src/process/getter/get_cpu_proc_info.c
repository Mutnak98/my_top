/*
** EPITECH PROJECT, 2026
** get_cpu_proc_info
** File description:
** get_cpu_proc_info
*/

#include "my_top.h"

long get_cpu_total(void)
{
    FILE *fp = fopen(F_STAT, "r");
    char *ln = NULL;
    size_t sz = 0;
    size_t len;
    long total = 0;
    char *info = NULL;

    if (!fp)
        return 0;
    len = getline(&ln, &sz, fp);
    for (int i = 1; my_strtokn(&info, ln, " ", i); i++) {
        total += atoi(info);
    }
    free_file(ln, fp);
    my_free((void **)&info);
    return total;
}

int get_last_time(cpid_t *last, int pid, int size)
{
    for (int i = 0; i < size; i++)
        if (last[i].pid == pid)
            return last[i].proc_time;
    return 0.0;
}

double proc_time_calulate(char **ln)
{
    char *utime = NULL;
    char *stime = NULL;
    double result = 0.0;
    int count = 0;

    for (int i = 0; (*ln)[i] != ')'; i++)
        count += 1;
    count += 1;
    my_strtokn(&utime, (*ln) + count, " ", 11);
    my_strtokn(&stime, (*ln) + count, " ", 12);
    result = atoi(utime) + atoi(stime);
    my_free((void **)&utime);
    my_free((void **)&stime);
    my_free((void **)ln);
    return result;
}

double get_proc_time(int pid)
{
    char *ln = NULL;
    size_t sz = 0;
    ssize_t len;
    FILE *fp;
    char *path = NULL;

    asprintf(&path, "/proc/%d/stat", pid);
    if (!path)
        return -1;
    fp = fopen(path, "r");
    free(path);
    if (!fp) {
        perror("Cannot open file stat");
        return -1;
    }
    len = getline(&ln, &sz, fp);
    if (len == -1)
        return -1;
    fclose(fp);
    return proc_time_calulate(&ln);
}

static void calcu_cpu(global_t *global, double d_proc, double d_total, int i)
{
    int pid = global->list_new[i].pid;
    int last_time;

    global->list_new[i].proc_time = get_proc_time(pid);
    last_time = get_last_time(global->list_last, pid, SIZE_LIST(global, 1));
    d_proc = global->list_new[i].proc_time - last_time;
    global->list_new[i].cpu = d_proc / d_total * 100;
    if (global->list_new[i].cpu > 100)
        global->list_new[i].cpu = 100;
}

void update_cpu_array(global_t *global)
{
    double d_total;
    double d_proc;
    int pid;

    global->setting.cpu_total_new = get_cpu_total();
    if (!global->list_last) {
        for (int i = 0; i < SIZE_LIST(global, 0); i++)
            global->list_new[i].proc_time = 0.0;
        global->setting.cpu_total_last = global->setting.cpu_total_new;
        return;
    }
    d_total = (global->setting.cpu_total_new - global->setting.cpu_total_last);
    d_total /= sysconf(_SC_NPROCESSORS_ONLN);
    for (int i = 0; i < SIZE_LIST(global, 0); i++) {
        pid = global->list_new[i].pid;
        calcu_cpu(global, d_proc, d_total, i);
    }
    global->setting.cpu_total_last = global->setting.cpu_total_new;
}
