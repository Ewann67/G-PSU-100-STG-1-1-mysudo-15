/*
** EPITECH PROJECT, 2025
** verification
** File description:
** verification
*/

#include <stdio.h>
#include "../include/sudo.h"

int verif(void)
{
    if (passwd()) {
        if (uid_verif())
            return 1;
        else {
            printf("toto is not in the sudoers file.\n");
            printf("This incident has been reported to the administrator.\n");
            return -1;
        }
    }
    printf("Sorry, try again.\n");
    return 0;
}

int state_verif(void)
{
    int state = 0;

    for (int i = 0; i < 3 && state != -1; i++) {
        state = verif();
        if (state)
            break;
    }
    if (state == -1 || state == 0)
        return 1;
    state = 0;
    return state;
}
