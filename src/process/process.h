/*
** EPITECH PROJECT, 2025
** my_top process
** File description:
** my_top process
*/

#ifndef MY_TOP_PROCESS_
    #define MY_TOP_PROCESS_
    #define F_STAT "/proc/stat"
    #include "fcntl.h"
    #define CLK_TCK sysconf(_SC_CLK_TCK)
    #define SIZE_LIST(global, i) global->setting.size_cpid_list[i]

typedef struct global global_t;

typedef struct mem_value
{
    double value;
    octet_t oct;
} mem_val_t;

typedef struct stat_file
{
    char *cmd;
    char *time;
    char state;
    char *pr;
    char *ni;
    mem_val_t virt;
} sf_t;

typedef struct cpu_pid_proc
{
    int pid;
    double proc_time;
    double cpu;
} cpid_t;

typedef struct process_data
{
    int pid;
    char *user;
    double res_save;
    mem_val_t res;
    mem_val_t shr;
    double cpu;
    double mem;
    struct stat_file sf;
    struct process_data *prev;
    struct process_data *next;
} process_data_t;

void top_process(global_t *global);
void clean_str(char **result);
void update_cpu_array(global_t *global);

// GETTER
void get_process_data(global_t *global);

void get_process(global_t *global);
void get_pr(char **pr);
void get_virt(char *virt_str, mem_val_t *virt);
char *get_proc_start(char *str_utime, char *str_stime);
void get_stat_data(char *name, sf_t *sf);
char *get_owner(char *name);
void get_res_shr(char *name, mem_val_t *res, mem_val_t *shr, double *res_save);
void get_mem_proc_info(char *name, process_data_t *proc, global_t *global);
long get_cpu_total(void);
void get_state(char *name, sf_t *stat_file);

#endif
