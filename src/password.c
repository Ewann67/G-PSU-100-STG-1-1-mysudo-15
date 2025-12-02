/*
** EPITECH PROJECT, 2025
** password
** File description:
** password
*/

#include <stdio.h>
#include <stdlib.h>
#include <crypt.h>
#include <unistd.h>
#include "../include/my.h"
#include "../include/sudo.h"

char *remove_newline(char *str)
{
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\n')
            str[i] = '\0';
    }
    return str;
}

char *get_password(void)
{
    char *line = NULL;
    size_t len = 0;
    ssize_t read = 0;

    printf("[sudo] password for %s: ", user_return());
    read = getline(&line, &len, stdin);
    if (read != -1)
        return line;
    else
        return NULL;
}

char *mdp_hash(char *hash_type)
{
    char *pwd = get_password();
    char *hash_entry = NULL;
    char *result = NULL;

    if (pwd == NULL)
        return NULL;
    hash_entry = crypt(remove_newline(pwd), hash_type);
    if (hash_entry == NULL) {
        free(pwd);
        return NULL;
    }
    result = malloc(sizeof(char) * (my_strlen(hash_entry) + 1));
    my_strcpy(result, hash_entry);
    free(pwd);
    return result;
}

int passwd(void)
{
    char *hash_entry = NULL;
    char *hash_shadow = NULL;
    char *format = NULL;
    int status = 0;

    hash_format(&hash_shadow, &format);
    hash_entry = mdp_hash(format);
    if (hash_entry == NULL)
        return 0;
    if (my_strcmp(hash_entry, hash_shadow))
        status = 1;
    free(hash_entry);
    free(hash_shadow);
    free(format);
    return status;
}
