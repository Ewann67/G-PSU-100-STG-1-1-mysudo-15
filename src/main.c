/*
** EPITECH PROJECT, 2025
** sudo
** File description:
** sudo
*/

#include "../include/sudo.h"
#include <stdlib.h>

void test(void)
{
    return;
}

int main(int argc, char **argv)
{
    if (h_verif(argc, argv))
        return 0;
    if (analyse_format(argc, argv))
        return 84;
    if (state_verif())
        return 84;
    if (argc > 1)
        if (argv[1][0] == '-')
            use_flag(argv[1]);
    return 0;
}
