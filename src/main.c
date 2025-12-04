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

int handle_cmd(char **argv)
{
    if (argv[1][0] == '-')
        return use_flag((const char **)argv);
    else
        if (execution((const char **)argv))
            return 84;
    return 0;
}

void print_usage(void)
{
    printf("usage: sudo -h | -K | -k | -V\n");
    printf("usage: sudo -v [-ABkNnS] [-g group] [-h host] [-p prompt]\n");
    printf("       [-u user]\n");
    printf("usage: sudo -l [-ABkNnS] [-g group] [-h host] [-p prompt]\n");
    printf("       [-U user] [-u user] [command [arg ...]]\n");
    printf("usage: sudo [-ABbEHkNnPS] [-r role] [-t type] [-C num]\n");
    printf("       [-D directory] [-g group] [-h host] [-p prompt]\n");
    printf("       [-R directory] [-T timeout] [-u user] [VAR=value]\n");
    printf("       [-i | -s] [command [arg ...]]\n");
    printf("usage: sudo -e [-ABkNnS] [-r role] [-t type] [-C num]\n");
    printf("       [-D directory] [-g group] [-h host] [-p prompt]\n");
    printf("       [-R directory] [-T timeout] [-u user] file ...\n");
}

int main(int argc, char **argv)
{
    if (argc == 1){
        print_usage();
        return 84;
    }
    if (h_verif(argc, argv))
        return 0;
    if (analyse_format(argc, argv))
        return 84;
    if (state_verif())
        return 84;
    if (uid_verif()){
        printf("%s is not in the sudoers file.\n", user_return());
        return 84;
    }
    if (argc > 1){
        return handle_cmd(argv);
    }
    return 0;
}
