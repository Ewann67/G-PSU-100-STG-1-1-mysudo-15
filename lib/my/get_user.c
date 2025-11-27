/*
** EPITECH PROJECT, 2025
** get_user
** File description:
** get_user
*/

#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>

char *get_user(void)
{
    struct passwd *pw = getpwuid(getuid());

    if (pw != NULL)
        return pw->pw_name;
    return NULL;
}
