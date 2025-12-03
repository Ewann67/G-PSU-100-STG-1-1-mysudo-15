/*
** EPITECH PROJECT, 2025
** uid_gid_parse
** File description:
** uid_gid_parse
*/

#include <stdlib.h>
#include "../include/my.h"
#include "../include/sudo.h"

int uid_parse(char *uid)
{
    char **tab = read_file("/etc/passwd");
    char *line = found_good_line_uid(tab, uid);

    free_all(tab);
    if (line == NULL)
        return 0;
    if (my_strcmp(line, user_return())){
        free(line);
        return 1;
    }
    free(line);
    return 0;
}

static int check_gid_member(char **tmp)
{
    if (virgule_process(tmp[3])) {
        free_all(tmp);
        return 1;
    } else {
        if (my_strcmp(tmp[3], user_return())){
            free_all(tmp);
            return 1;
        }
    }
    free_all(tmp);
    return 0;
}

int gid_parse(char *gid)
{
    char **tab = read_file("/etc/group");
    char *line = found_good_line_gid(tab, gid);
    char **tmp;

    if (line == NULL) {
        free_all(tab);
        return 0;
    }
    tmp = my_str_to_word_array_delim(line, ':');
    free_all(tab);
    return check_gid_member(tmp);
}
