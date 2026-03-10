/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** port.cpp - PORT command handler
*/

#include "MyFtp.hpp"
#include <sstream>

int Commands::cmd_port(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];
    int h1 = 0, h2 = 0, h3 = 0, h4 = 0, p1 = 0, p2 = 0;
    char sep;

    std::istringstream iss(args);
    iss >> h1 >> sep >> h2 >> sep >> h3 >> sep >> h4 >> sep >> p1 >> sep >> p2;
    if (iss.fail()) {
        Commands::queue_reply(cl,
            "501 Syntax error in parameters or arguments.\r\n");
        return 0;
    }
    if (cl->pasv_listen_fd >= 0) {
        close(cl->pasv_listen_fd);
        cl->pasv_listen_fd = -1;
    }
    cl->port_addr = htonl(
        (h1 << 24) | (h2 << 16) | (h3 << 8) | h4);
    cl->port_port = (p1 << 8) | p2;
    cl->pasv_mode = false;
    cl->data_ready = true;
    Commands::queue_reply(cl, "200 PORT command successful.\r\n");
    return 0;
}
