/*
** EPITECH PROJECT, 2025
** group_verif
** File description:
** group_verif
*/

#include <stdlib.h>
#include "../include/my.h"
#include "../include/sudo.h"

static int virgule_verif(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        if (str[i] == ',')
            return 1;
    return 0;
}

static int virgule_cmp(char **str, char *usr)
{
    for (int i = 0; str[i] != NULL; i++)
        if (my_strcmp(str[i], usr)){
            free_all(str);
            return 1;
        }
    return 0;
}

int final_verif(char *str)
{
    char *user = user_return();
    char **tmp;
    char **new = my_str_to_word_array_delim(str, ':');

    for (int i = 0; new[i] != NULL; i++) {
        if (virgule_verif(new[i])) {
            tmp = my_str_to_word_array_delim(new[i], ',');
            free_all(new);
            return virgule_cmp(tmp, user);
        }
        if (my_strcmp(user, new[i])){
            free_all(new);
            return 1;
        }
    }
    return 0;
}

int groups_reads(char *groups)
{
    char **str = read_file("/etc/group");
    char *line = found_good_line_groups(str, groups);
    int result;

    if (line == NULL) {
        free_all(str);
        return 0;
    }
    result = final_verif(line);
    free_all(str);
    return result;
}

int virgule_process(char *str)
{
    char **tmp;
    char *user = user_return();

    tmp = my_str_to_word_array_delim(str, ',');
    if (virgule_cmp(tmp, user))
        return 1;
    free(user);
    free_all(tmp);
    return 0;
}
