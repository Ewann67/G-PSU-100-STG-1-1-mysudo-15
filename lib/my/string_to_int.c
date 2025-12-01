/*
** EPITECH PROJECT, 2025
** string_to_int
** File description:
** string_to_int
*/

#include "my.h"

int string_to_int(char *str)
{
    int result = 0;
    int expo = 0;

    for (int i = my_strlen(str) - 1; i >= 0; i--){
        result = result + (int)(str[i] - '0') * my_pow(10, expo);
        expo++;
    }
    return result;
}
