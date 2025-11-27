/*
** EPITECH PROJECT, 2025
** put_at_begin
** File description:
** put_at_begin
*/

#include "my.h"
#include <stdlib.h>

char *put_at_begin(char *str, char c)
{
    int j = 0;
    char *new_str = malloc(sizeof(char) * my_strlen(str) + 2);

    new_str[0] = c;
    for (int i = 1; str[j] != '\0'; i++){
        new_str[i] = str[j];
        j++;
    }
    new_str[j + 1] = '\0';
    return new_str;
}
