/*
** EPITECH PROJECT, 2025
** my.h_2
** File description:
** my.h_2
*/

#include <stdarg.h>

#ifndef SUDO_H
    #define SUDO_H
void test(const char **str);
typedef struct sudo_flags {
    char *str;
    int (*pf)(const char **);
} sudo_flags_t;
extern const sudo_flags_t su_flags[2];
int u_flag(const char **str);
int g_flag(const char **str);
int execution(const char **str);
int analyse_format(int argc, char **argv);
int use_flag(const char **str);
void free_all(char **str);
char *shadow_line(void);
int uid_verif(void);
void hash_format(char **hash, char **format);
int cmd_cmpt(char **argv);
char **get_command(int argc, char **argv);
char *remove_newline(char *str);
char *get_password(void);
char *mdp_hash(char *hash_type);
int passwd(void);
char **read_file(const char *path);
int flag_pos(int argc, char **argv);
int verif(void);
int state_verif(void);
void h_print(void);
char *user_return(void);
int h_verif(int argc, char **argv);
char *found_good_line_groups(char **str, char *target);
char *found_good_line_uid(char **str, char *target);
char *found_good_line_gid(char **str, char *target);
char *good_line(char **str, char *target, int *i);
int final_verif(char *str);
int groups_reads(char *groups);
int virgule_process(char *str);
int uid_parse(char *uid);
int gid_parse(char *gid);
int arg_verif(char *str);
#endif
