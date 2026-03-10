/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** server.cpp - Server constructor, destructor, run, socket setup
*/

#include "MyFtp.hpp"
#include <cerrno>

Server::Server(const ftp_config_t &cfg) : conf(cfg), listen_fd(-1)
{
    if (setup_socket() != 0) {
        if (listen_fd >= 0)
            close(listen_fd);
        throw std::runtime_error("Failed to setup server");
    }
}

Server::~Server()
{
    for (size_t i = 0; i < pfds.size(); i++)
        close(pfds[i].fd);
}

int Server::add_pfd(int fd)
{
    struct pollfd pfd = {};

    pfd.fd = fd;
    pfd.events = POLLIN;
    pfds.push_back(pfd);
    clients.push_back(ftp_client_t());
    return 0;
}

int Server::setup_socket()
{
    struct sockaddr_in addr = {};
    int opt = 1;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1)
        return -1;
    setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(conf.port);
    if (bind(listen_fd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
        return -1;
    if (listen(listen_fd, SOMAXCONN) == -1)
        return -1;
    return add_pfd(listen_fd);
}

void Server::reap_children()
{
    int status = 0;
    pid_t pid = 0;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (size_t i = 1; i < pfds.size(); i++) {
            if (clients[i].transfer_pid == pid) {
                if (WIFEXITED(status) && WEXITSTATUS(status) == 0)
                    Commands::queue_reply(&clients[i],
                        "226 Closing data connection.\r\n");
                else
                    Commands::queue_reply(&clients[i],
                        "426 Connection closed; transfer aborted.\r\n");
                clients[i].transfer_pid = 0;
                break;
            }
        }
    }
}

int Server::run()
{
    int ret = 0;

    while (true) {
        for (size_t i = 1; i < pfds.size(); i++) {
            if (!clients[i].write_buf.empty())
                pfds[i].events = POLLIN | POLLOUT;
            else
                pfds[i].events = POLLIN;
        }
        ret = poll(pfds.data(), pfds.size(), 100);
        if (ret == -1 && errno != EINTR)
            return -1;
        reap_children();
        if (ret > 0 && process_events() != 0)
            return -1;
    }
    return 0;
}
