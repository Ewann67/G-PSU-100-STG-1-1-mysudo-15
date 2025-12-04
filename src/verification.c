/*
** EPITECH PROJECT, 2025
** verification
** File description:
** verification
*/

#include <unistd.h>
#include <stdio.h>
#include "../include/sudo.h"

int verif(void)
{
    if (passwd()) {
        return 1;
    }
    return 0;
}

int state_verif(void)
{
    int state = 0;
    int cmpt = 0;

    if (getuid() == 0)
        return 0;
    for (int i = 0; i < 3 && state != -1; i++) {
        state = verif();
        if (state)
            break;
        if (i < 2){
            printf("Sorry, try again.\n");
            continue;
        }
        printf("my_sudo: 3 incorrect password attempts\n");
    }
    if (state == -1 || state == 0)
        return 1;
    state = 0;
    return state;
}
