/*
** EPITECH PROJECT, 2025
** sudo
** File description:
** sudo
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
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

int handle_cmd(char **argv)
{
    if (argv[1][0] == '-')
        return use_flag((const char **)argv);
    else
        if (execution((const char **)argv))
            return 84;
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 1)
        return 84;
    if (h_verif(argc, argv))
        return 0;
    if (analyse_format(argc, argv))
        return 84;
    if (state_verif())
        return 84;
    if (argc > 1){
        return handle_cmd(argv);
    }
}
