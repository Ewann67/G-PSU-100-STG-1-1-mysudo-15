/*
** EPITECH PROJECT, 2025
** file_reader
** File description:
** file_reader
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/stat.h>
#include "../include/my.h"
#include "../include/sudo.h"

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

static char *good_line(char **str, char *target, int *i)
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

char *found_good_line_groups(char **str, char *target)
{
    int i = 0;

    return good_line(str, target, &i);
}

static char *good_line_uid(char **str, char *target, int *i)
{
    char **tmp;
    char *user;

    if (str[*i] == NULL)
        return NULL;
    tmp = my_str_to_word_array_delim(str[*i], ':');
    if (tmp[2] != NULL && my_strcmp(tmp[2], target)) {
        user = malloc(sizeof(char) * my_strlen(tmp[0]) + 1);
        my_strcpy(user, tmp[0]);
        user[my_strlen(user)] = '\0';
        free_all(tmp);
        return user;
    }
    free_all(tmp);
    *i += 1;
    return good_line_uid(str, target, i);
}

char *found_good_line_uid(char **str, char *target)
{
    int i = 0;

    return good_line_uid(str, target, &i);
}

static char *good_line_gid(char **str, char *target, int *i)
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
    return good_line_gid(str, target, i);
}

char *found_good_line_gid(char **str, char *target)
{
    int i = 0;

    return good_line_gid(str, target, &i);
}
