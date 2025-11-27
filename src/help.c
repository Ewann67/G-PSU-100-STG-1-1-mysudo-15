/*
** EPITECH PROJECT, 2025
** help
** File description:
** help
*/

#include <stdio.h>
#include "../include/my.h"

void h_print(void)
{
    printf("usage: ./my_sudo -h\n");
    printf("usage: ./my_sudo [-ug] [command [args ...]]\n");
}

int h_verif(int argc, char **argv)
{
    if (argc > 1){
        if (my_strcmp("-h", argv[1])){
            h_print();
            return 1;
        }
    }
    return 0;
}
