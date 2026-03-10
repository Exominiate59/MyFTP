/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** pwd.cpp - PWD command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_pwd(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];

    (void)args;
    Commands::queue_reply(cl, "257 \"" + cl->cwd + "\"\r\n");
    return 0;
}
