/*
** EPITECH PROJECT, 2025
** sudo
** File description:
** sudo
*/

#include <stdio.h>
#include "../include/sudo.h"

int test(const char *str)
{
    return 0;
}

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

int main(int argc, char **argv)
{
    if (analyse_format(argc, argv))
        return 84;
    if (state_verif())
        return 84;
}
