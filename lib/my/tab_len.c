/*
** EPITECH PROJECT, 2025
** tab_len
** File description:
** tab_len
*/

#include <stddef.h>

int tab_len(char **str)
{
    int cmpt = 0;

    for (int i = 0; str[i] != NULL; i++)
        cmpt++;
    return cmpt;
}
