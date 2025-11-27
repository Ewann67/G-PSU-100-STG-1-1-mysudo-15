/*
** EPITECH PROJECT, 2025
** args
** File description:
** args
*/

#include "../include/sudo.h"
#include "../include/my.h"

const sudo_flags_t su_flags[3] = {
    {"-h", &test},
    {"-u", &test},
    {"-g", &test},
};
int verif_struct(const char *str)
{
    for (int i = 0; i < 3; i++)
        if (my_strcmp(su_flags[i].str, str))
            return 0;
    return 1;
}

int error_handling(int argc, char **argv)
{
    for (int i = 0; i < argc; i++)
        if (argv[i][0] == '-')
            return verif_struct(argv[i]);
    return 0;
}

int analyse_format(int argc, char **argv)
{
    if (error_handling(argc, argv))
        return 1;
    return 0;
}
