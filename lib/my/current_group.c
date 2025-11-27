/*
** EPITECH PROJECT, 2025
** current_group
** File description:
** current_group
*/

#include <unistd.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>

char *current_group(void)
{
    uid_t uid = getuid();
    struct passwd *pw = getpwuid(uid);
    struct group *gr;

    if (pw != NULL)
        gr = getgrgid(pw->pw_gid);
    if (gr != NULL)
        return gr->gr_name;
    return NULL;
}
