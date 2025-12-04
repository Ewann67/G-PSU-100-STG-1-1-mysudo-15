/*
** EPITECH PROJECT, 2025
** verif_user
** File description:
** verif_user
*/

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "../include/my.h"
#include "../include/sudo.h"

static int check_gid_group(char *str)
{
    char *tmp;
    int result;

    tmp = cutting(2, 5, str);
    result = gid_parse(tmp);
    free(tmp);
    return result;
}

static int check_group(char *str)
{
    char **tab;
    int result;
    char *tmp;

    tab = my_str_to_word_array_delim(str, '\t');
    tmp = cutting(1, my_strlen(tab[0]), tab[0]);
    result = groups_reads(tmp);
    free(tmp);
    free_all(tab);
    return result;
}

static int check_uid(char *str)
{
    char *tmp;
    int result;

    tmp = cutting(1, 4, str);
    result = uid_parse(tmp);
    free(tmp);
    return result;
}

static int check_user(char *str)
{
    char **tab;
    char *user = user_return();
    int result = 0;

    tab = my_str_to_word_array_delim(str, '\t');
    if (tab[0] != NULL && my_strcmp(tab[0], user)){
        result = 1;
    }
    free(user);
    free_all(tab);
    return result;
}

int arg_verif(char *str)
{
    int result = 0;

    if (str[0] == '%' && str[1] == '#')
        result = check_gid_group(str);
    if (str[0] == '%' && result != 1)
        result = check_group(str);
    if (str[0] == '#' && my_isnumeric(str[1]) && result != 1)
        result = check_uid(str);
    if (str[0] != '%' && str[0] != '#' &&
        result != 1 && my_isalpha(str[1]) && my_isalpha(str[0])){
        result = check_user(str);
    }
    if (result)
        return 1;
    return 0;
}

int uid_verif(void)
{
    char **str = read_file("/etc/sudoers");

    if (getuid() == 0)
        return 0;
    for (int i = 0; str[i] != NULL; i++) {
        if (arg_verif(str[i])){
            free_all(str);
            return 0;
        }
    }
    free_all(str);
    return 1;
}
