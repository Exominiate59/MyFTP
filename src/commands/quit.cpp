/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** quit.cpp - QUIT command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_quit(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];

    (void)args;
    Commands::queue_reply(cl,
        "221 Service closing control connection.\r\n");
    cl->disconnect = true;
    return 0;
}
