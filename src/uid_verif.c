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
    char *tmp;
    int result;

    tmp = cutting(1, my_strlen(str), str);
    result = groups_reads(tmp);
    free(tmp);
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
    char *user = user_return();
    int result = 0;

    if (my_strcmp(str, user)){
        result = 1;
    }
    free(user);
    return result;
}

static int is_valid_sudoers_line(char *str)
{
    if (!str || str[0] == '\0')
        return 0;
    if (str[0] == '#' && my_isnumeric(str[1]) != 1 || str[0] == '@')
        return 0;
    if (my_strncmp2(str, "Defaults", 8) == 0)
        return 0;
    return 1;
}

static char *extract_first_column(char *str)
{
    int i = 0;
    char *result;

    while (str[i] != '\0' && str[i] != ' ' && str[i] != '\t')
        i++;
    if (i == 0)
        return NULL;
    result = malloc(sizeof(char) * (i + 1));
    my_strncpy(result, str, i);
    result[i] = '\0';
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
    char *first_col;

    if (getuid() == 0)
        return 0;
    for (int i = 0; str[i] != NULL; i++) {
        if (!is_valid_sudoers_line(str[i]))
            continue;
        first_col = extract_first_column(str[i]);
        if (!first_col)
            continue;
        if (arg_verif(first_col)){
            free(first_col);
            free_all(str);
            return 0;
        }
        free(first_col);
    }
    free_all(str);
    return 1;
}
