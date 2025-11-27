/*
** EPITECH PROJECT, 2025
** my.h_2
** File description:
** my.h_2
*/

#include <stdarg.h>

#ifndef SUDO_H
    #define SUDO_H
typedef struct sudo_flags {
    char *str;
    int (*pf)(const char *);
} sudo_flags_t;
int test(const char *str);
int analyse_format(int argc, char **argv);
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
#endif
