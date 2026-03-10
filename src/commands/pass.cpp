/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** pass.cpp - PASS command handler
*/

#include "MyFtp.hpp"
#include <algorithm>

static std::string to_lower(std::string str)
{
    std::transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

int Commands::cmd_pass(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];

    if (!cl->has_username) {
        Commands::queue_reply(cl, "503 Bad sequence of commands.\r\n");
        return 0;
    }
    if (to_lower(cl->username) == "anonymous" && args.empty()) {
        cl->logged_in = true;
        Commands::queue_reply(cl, "230 User logged in, proceed.\r\n");
    } else {
        cl->logged_in = false;
        cl->has_username = false;
        cl->username.clear();
        Commands::queue_reply(cl, "530 Not logged in.\r\n");
    }
    return 0;
}
