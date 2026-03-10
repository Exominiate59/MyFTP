/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** pasv.cpp - PASV command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_pasv(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int listen_fd = -1;
    int opt = 1;
    unsigned char *ip = nullptr;
    uint16_t port = 0;
    char reply[256];

    (void)args;
    if (cl->pasv_listen_fd >= 0) {
        close(cl->pasv_listen_fd);
        cl->pasv_listen_fd = -1;
    }
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        Commands::queue_reply(cl, "425 Can't open data connection.\r\n");
        return 0;
    }
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = 0;
    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0 ||
        listen(listen_fd, 1) < 0) {
        close(listen_fd);
        Commands::queue_reply(cl, "425 Can't open data connection.\r\n");
        return 0;
    }
    getsockname(listen_fd, (struct sockaddr *)&addr, &len);
    port = ntohs(addr.sin_port);
    getsockname(cl->fd, (struct sockaddr *)&addr, &len);
    ip = (unsigned char *)&addr.sin_addr.s_addr;
    cl->pasv_listen_fd = listen_fd;
    cl->pasv_mode = true;
    cl->data_ready = true;
    std::snprintf(reply, sizeof(reply),
        "227 Entering Passive Mode (%d,%d,%d,%d,%d,%d).\r\n",
        ip[0], ip[1], ip[2], ip[3], port / 256, port % 256);
    Commands::queue_reply(cl, reply);
    return 0;
}
