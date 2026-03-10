/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** cdup.cpp - CDUP command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_cdup(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *client = &srv->clients[pfd_idx];

    (void)args;
    std::string resolved = resolve_path(srv->conf.home_path, client->cwd, "..");
    if (resolved.empty()) {
        client->cwd = "/";
        Commands::queue_reply(client, "200 Directory successfully changed.\r\n");
        return 0;
    }
    client->cwd = get_ftp_path(srv->conf.home_path, resolved);
    Commands::queue_reply(client, "200 Directory successfully changed.\r\n");
    return 0;
}
