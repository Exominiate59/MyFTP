/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** dele.cpp - DELE command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_dele(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];

    if (args.empty()) {
        Commands::queue_reply(cl,
            "501 Syntax error in parameters or arguments.\r\n");
        return 0;
    }
    std::string resolved = resolve_path(srv->conf.home_path, cl->cwd, args);
    if (resolved.empty()) {
        Commands::queue_reply(cl,
            "550 Requested action not taken.\r\n");
        return 0;
    }
    if (unlink(resolved.c_str()) != 0) {
        Commands::queue_reply(cl,
            "550 Requested action not taken.\r\n");
        return 0;
    }
    Commands::queue_reply(cl, "250 Requested file action okay.\r\n");
    return 0;
}
