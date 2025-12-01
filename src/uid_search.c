/*
** EPITECH PROJECT, 2025
** uid
** File description:
** uid
*/

#include <unistd.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include "../include/my.h"
#include "../include/sudo.h"

static char *found_good_line(char **str, char *uid, int *i)
{
    char **tmp;
    char *user;

    if (str[*i] == NULL)
        return NULL;
    tmp = my_str_to_word_array_delim(str[*i], ':');
    if (tmp[2] != NULL && my_strcmp(tmp[2], uid)) {
        user = malloc(sizeof(char) * my_strlen(tmp[0]) + 1);
        my_strcpy(user, tmp[0]);
        user[my_strlen(user)] = '\0';
        free_all(tmp);
        return user;
    }
    free_all(tmp);
    *i += 1;
    return found_good_line(str, uid, i);
}

char *user_return(void)
{
    char **str = read_file("/etc/passwd");
    char *nb = int_to_string(getuid());
    char *user;
    int i = 0;

    user = found_good_line(str, nb, &i);
    free(nb);
    free_all(str);
    return user;
}
