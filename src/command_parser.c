/*
** EPITECH PROJECT, 2025
** command_parser
** File description:
** command_parser
*/

#include <stdlib.h>

int cmd_cmpt(char **argv)
{
    int count = 0;

    for (int i = 1; argv[i] != NULL; i++) {
        if (argv[i][0] != '-')
            count++;
    }
    return count;
}

char **get_command(int argc, char **argv)
{
    int cmd_index = 0;
    char **command = malloc(sizeof(char *) * (cmd_cmpt(argv) + 1));

    command[cmd_cmpt(argv)] = NULL;
    for (int i = 1; i < argc; i++) {
        if (argv[i][0] != '-') {
            command[cmd_index] = argv[i];
            cmd_index++;
        }
    }
    return command;
}
