/*
** EPITECH PROJECT, 2025
** args
** File description:
** args
*/

#include "../include/sudo.h"
#include "../include/my.h"

const sudo_flags_t su_flags[2] = {
    {"-u", &u_flag},
    {"-g", &g_flag},
};

int verif_struct(const char *str)
{
    for (int i = 0; i < 2; i++)
        if (my_strcmp(su_flags[i].str, str))
            return 0;
    return 1;
}

int analyse_format(int argc, char **argv)
{
    if (flag_pos(argc, argv) == 1){
        if (verif_struct(argv[1]))
            return 1;
    }
    return 0;
}
