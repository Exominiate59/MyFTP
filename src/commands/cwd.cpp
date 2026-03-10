/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** cwd.cpp - CWD command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_cwd(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *client = &srv->clients[pfd_idx];
    struct stat sb;

    if (args.empty()) {
        Commands::queue_reply(client,
            "501 Syntax error in parameters or arguments.\r\n");
        return 0;
    }
    std::string resolved = resolve_path(srv->conf.home_path, client->cwd, args);
    if (resolved.empty()) {
        Commands::queue_reply(client,
            "550 Failed to change directory.\r\n");
        return 0;
    }
    if (stat(resolved.c_str(), &sb) != 0 || !S_ISDIR(sb.st_mode)) {
        Commands::queue_reply(client,
            "550 Failed to change directory.\r\n");
        return 0;
    }
    client->cwd = get_ftp_path(srv->conf.home_path, resolved);
    Commands::queue_reply(client,
        "250 Directory successfully changed.\r\n");
    return 0;
}
