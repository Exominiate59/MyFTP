/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** user.cpp - USER command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_user(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];

    if (args.empty()) {
        Commands::queue_reply(cl,
            "501 Syntax error in parameters or arguments.\r\n");
        return 0;
    }
    cl->logged_in = false;
    cl->has_username = true;
    cl->username = args;
    Commands::queue_reply(cl, "331 User name okay, need password.\r\n");
    return 0;
}
