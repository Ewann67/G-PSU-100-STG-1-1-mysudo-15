/*
** EPITECH PROJECT, 2025
** verif_user
** File description:
** verif_user
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include "../include/my.h"
#include "../include/sudo.h"

char *good_line(char **str, char *target, int *i)
{
    char **tmp;
    if (str[*i] == NULL)
        return NULL;
    tmp = my_str_to_word_array_delim(str[*i], ':');
    if (tmp[0] != NULL && my_strcmp(tmp[0], target)) {
        free_all(tmp);
        return str[*i];
    }
    free_all(tmp);
    *i += 1;
    return good_line(str, target, i);
}

static char *found_good_line_groups(char **str, char *target)
{
    int i = 0;

    return good_line(str, target, &i);
}

char **read_file(const char *path)
{
    struct stat filestat;
    char *buf;
    char **str;
    int fd = open(path, O_RDONLY);

    stat(path, &filestat);
    buf = malloc(sizeof(char) * (filestat.st_size + 1));
    buf[filestat.st_size] = '\0';
    read(fd, buf, filestat.st_size);
    str = my_str_to_word_array_delim(buf, '\n');
    close(fd);
    free(buf);
    return str;
}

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

char *good_line_uid(char **str, char *target, int *i)
{
    char **tmp;
    if (str[*i] == NULL)
        return NULL;
    tmp = my_str_to_word_array_delim(str[*i], ':');
    if (tmp[2] != NULL && my_strcmp(tmp[2], target)) {
        free_all(tmp);
        return str[*i];
    }
    free_all(tmp);
    *i += 1;
    return good_line_uid(str, target, i);
}

static char *found_good_line_uid(char **str, char *target)
{
    int i = 0;

    return good_line_uid(str, target, &i);
}

int uid_parse(char *uid)
{
    char **tab = read_file("/etc/passwd");
    char *line = found_good_line_uid(tab, uid);

    free_all(tab);
    printf("%s\n", line);
    free(line);
}

int arg_verif(char *str)
{
    char **tab;
    char *tmp;
    int result = 0;

/*     if (str[0] == '%'){
        tab = my_str_to_word_array(str);
        result = groups_reads(tab[1]);
        free_all(tab);
        } */
    if (str[0] == '#' && my_isnumeric(str[1])){
        tmp = cutting(1, 5, str);
        uid_parse(tmp);
        free(tmp);
    }
    if (result)
        return 1;
    return 0;
}

int uid_verif(void)
{
    char **str = read_file("/etc/sudoers");

    for (int i = 0; str[i] != NULL; i++) {
        if (arg_verif(str[i])){
            free_all(str);
            return 1;
        }
    }
    free_all(str);
    return 0;
}
