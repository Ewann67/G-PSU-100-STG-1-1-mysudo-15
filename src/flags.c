/*
** EPITECH PROJECT, 2025
** flags
** File description:
** flags
*/

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include "../include/sudo.h"
#include "../include/my.h"

static char *found_good_line(char **str, char *user, int *i)
{
    char **tmp;
    char *uid;

    if (str[*i] == NULL)
        return NULL;
    tmp = my_str_to_word_array_delim(str[*i], ':');
    if (tmp[0] != NULL && my_strcmp(tmp[0], user)) {
        uid = malloc(sizeof(char) * my_strlen(tmp[3]) + 1);
        my_strcpy(uid, tmp[2]);
        uid[my_strlen(uid)] = '\0';
        free_all(tmp);
        return uid;
    }
    free_all(tmp);
    *i += 1;
    return found_good_line(str, user, i);
}

static char *found_good_line2(char **str, char *user, int *i)
{
    char **tmp;
    char *uid;

    if (str[*i] == NULL)
        return NULL;
    tmp = my_str_to_word_array_delim(str[*i], ':');
    if (tmp[0] != NULL && my_strcmp(tmp[0], user)) {
        uid = malloc(sizeof(char) * my_strlen(tmp[2]) + 1);
        my_strcpy(uid, tmp[2]);
        uid[my_strlen(uid)] = '\0';
        free_all(tmp);
        return uid;
    }
    free_all(tmp);
    *i += 1;
    return found_good_line2(str, user, i);
}

static int set_privileges(int gid_num, int uid_num)
{
    if (setgid(gid_num) != 0)
        return 1;
    if (setuid(uid_num) != 0)
        return 1;
    return 0;
}

static int parse_user_ids(char **tmp, int *uid_num, int *gid_num)
{
    if (!tmp || !tmp[2] || !tmp[3]){
        free_all(tmp);
        return 1;
    }
    *uid_num = string_to_int(tmp[2]);
    *gid_num = string_to_int(tmp[3]);
    return 0;
}

int g_flag(const char **str)
{
    int i = 0;
    char **file = read_file("/etc/group");
    char *gid = found_good_line2(file, (char *)str[2], &i);
    int gid_num = 0;

    gid_num = string_to_int(gid);
    if (!gid){
        printf("sudo: unknown group %s\n", str[2]);
        free_all(file);
        free(gid);
        return 1;
    }
    free_all(file);
    free(gid);
    if (setgid(gid_num) != 0)
        printf("Failed to change gid to %s\n", str[2]);
    return 0;
}

int u_flag(const char **str)
{
    int i = 0;
    char **file = read_file("/etc/passwd");
    char *line = good_line(file, (char *)str[2], &i);
    char **tmp = NULL;
    int uid_num = 0;
    int gid_num = 0;

    if (!line){
        printf("sudo: unknown user %s\n", str[2]);
        free_all(file);
        return 1;
    }
    tmp = my_str_to_word_array_delim(line, ':');
    if (parse_user_ids(tmp, &uid_num, &gid_num) != 0){
        free_all(file);
        return 1;
    }
    free_all(tmp);
    free_all(file);
    return set_privileges(gid_num, uid_num);
}

char **new_tab(char **str, int begin)
{
    int cmpt = 0;
    int j = 0;
    char **new_tab = NULL;

    for (int i = begin; str[i] != NULL; i++)
        cmpt++;
    new_tab = malloc(sizeof(char *) * (cmpt + 1));
    for (int i = begin; str[i] != NULL; i++){
        new_tab[j] = malloc(sizeof(char) * my_strlen(str[i]) + 1);
        my_strcpy(new_tab[j], str[i]);
        j++;
    }
    new_tab[j] = NULL;
    return new_tab;
}

int execution(const char **str)
{
    int begin = 1;
    char **new_str;

    if (str[1][0] == '-')
        begin += 2;;
    new_str = new_tab((char **)str, begin);
    if (execvp(str[begin], new_str) == -1){
        free_all(new_str);
        return 1;
    }
    free_all(new_str);
    return 0;
}
