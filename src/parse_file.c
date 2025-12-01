/*
** EPITECH PROJECT, 2025
** shadow
** File description:
** shadow
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include "../include/my.h"
#include "../include/sudo.h"

static int line_iterate(char *str, char *usr)
{
    for (int i = 0; str[i] != '\0'; i++){
        if (usr[i] == '\0')
            return 1;
        if (str[i] != usr[i])
            break;
    }
    return 0;
}

void free_all(char **str)
{
    for (int i = 0; str[i] != NULL; i++){
        free(str[i]);
    }
    free(str);
}

static char *found(char **str)
{
    char *usr = user_return();
    char *temp = NULL;
    char *usr_with_colon = malloc(sizeof(char) * (my_strlen(usr) + 2));

    my_strcpy(usr_with_colon, usr);
    my_strcat(usr_with_colon, ":");
    for (int i = 0; str[i] != NULL; i++){
        if (line_iterate(str[i], usr_with_colon) == 1){
            temp = malloc(sizeof(char) * (my_strlen(str[i]) + 1));
            my_strcpy(temp, str[i]);
            break;
        }
    }
    free(usr_with_colon);
    free_all(str);
    return temp;
}

char *shadow_line(void)
{
    struct stat filestat;
    char *buf;
    char **str;
    int fd = open("/etc/shadow", O_RDONLY);

    stat("/etc/shadow", &filestat);
    buf = malloc(sizeof(char) * (filestat.st_size + 1));
    buf[filestat.st_size] = '\0';
    read(fd, buf, filestat.st_size);
    str = my_str_to_word_array_delim(buf, '\n');
    free(buf);
    close(fd);
    return found(str);
}

int last_type(char *str)
{
    int cmpt = 0;

    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] == '$')
            cmpt = i;
    }
    return cmpt;
}

char *hashing(char *str)
{
    int cmpt = 0;
    int i;
    char *final = malloc(sizeof(char) * (last_type(str) + 1));

    final[my_strlen(str)] = '\0';
    for (i = 0; str[i] != '\0' && i <= last_type(str); i++){
        if (str[i] == '$')
            cmpt++;
        final[i] = str[i];
    }
    final[i] = '\0';
    return final;
}

void hash_format(char **hash, char **format)
{
    char *str = shadow_line();
    char **str2 = my_str_to_word_array_delim(str, ':');

    *hash = malloc(sizeof(char) * (my_strlen(str2[1]) + 1));
    my_strcpy(*hash, str2[1]);
    *format = hashing(str2[1]);
    free_all(str2);
    free(str);
}
