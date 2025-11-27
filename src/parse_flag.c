/*
** EPITECH PROJECT, 2025
** flag
** File description:
** flag
*/

#include "../include/sudo.h"
#include "../include/my.h"

int flag_pos(int argc, char **argv)
{
    for (int i = 1; i < argc; i++){
        if (argv[i][0] == '-')
            return i;
    }
    return 0;
}

int main(int argc, char **argv)
{
    
    return 0;
}