#include <unistd.h>
#include <pwd.h>
#include "include/my.h"
#include <sys/types.h>

char *get_user(void)
{
    struct passwd *pw = getpwuid(getuid());
    if (pw != NULL)
        return pw->pw_name;
    return NULL;
}
