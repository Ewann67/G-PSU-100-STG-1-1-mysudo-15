/*
** EPITECH PROJECT, 2025
** cutting
** File description:
** cutting
*/

#include <stdio.h>
#include <stdlib.h>

char *cutting(int begin, int end, char *str)
{
    int j = 0;
    char *new_str = malloc(sizeof(char) * (end - begin) + 1);

    for (int i = begin; i < end || j == end - begin; i++){
        new_str[j] = str[i];
        j++;
    }
    new_str[j] = '\0';
    return new_str;
}
