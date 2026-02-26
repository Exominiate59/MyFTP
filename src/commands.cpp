/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** commands.cpp
*/

#include "MyFtp.hpp"

static const struct {
    const char *name;
    int (*handler)(ftp_server_t *, int, char *);
} commands[] = {
    { "QUIT", cmd_quit },
    { nullptr, nullptr }
};

static void send_reply(int fd, const char *msg)
{
    write(fd, msg, std::strlen(msg));
}

int parse_command(ftp_server_t *srv, int pfd_idx, char *line)
{
    char *cmd = line;
    char *args = nullptr;
    int fd = srv->pfds[pfd_idx].fd;

    while (*cmd == ' ')
        cmd++;
    args = cmd;
    while (*args && *args != ' ')
        args++;
    if (*args) {
        *args = '\0';
        args++;
        while (*args == ' ')
            args++;
    }
    for (int i = 0; cmd[i]; i++)
        if (cmd[i] >= 'a' && cmd[i] <= 'z')
            cmd[i] -= 32;
    for (int i = 0; commands[i].name != nullptr; i++) {
        if (std::strcmp(cmd, commands[i].name) == 0)
            return commands[i].handler(srv, pfd_idx, args);
    }
    send_reply(fd, "500 Unknown command.\r\n");
    return 0;
}
