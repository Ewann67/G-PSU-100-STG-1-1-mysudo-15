/*
** EPITECH PROJECT, 2025
** sudo
** File description:
** sudo
*/

#include "../include/sudo.h"
#include <stdlib.h>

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
