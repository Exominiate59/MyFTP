/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** quit.cpp
*/

#include "MyFtp.hpp"

int cmd_quit(ftp_server_t *srv, int pfd_idx, char *args)
{
    int fd = srv->pfds[pfd_idx].fd;

    (void)args;
    write(fd, "221 Service closing control connection.\r\n",
        std::strlen("221 Service closing control connection.\r\n"));
    remove_pfd(srv, fd);
    return 1;
}
