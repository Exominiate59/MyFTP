/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** client.cpp - Client accept, remove, I/O handling, event processing
*/

#include "MyFtp.hpp"

int Server::remove_pfd(int fd)
{
    for (size_t i = 0; i < pfds.size(); i++) {
        if (pfds[i].fd != fd)
            continue;
        if (clients[i].pasv_listen_fd >= 0)
            close(clients[i].pasv_listen_fd);
        if (clients[i].transfer_pid > 0)
            kill(clients[i].transfer_pid, SIGTERM);
        close(fd);
        size_t last = pfds.size() - 1;
        pfds[i] = pfds[last];
        clients[i] = clients[last];
        pfds.pop_back();
        clients.pop_back();
        return 0;
    }
    return -1;
}

int Server::accept_client()
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int fd = accept(listen_fd, (struct sockaddr *)&addr, &len);

    if (fd == -1)
        return -1;
    add_pfd(fd);
    size_t idx = pfds.size() - 1;
    clients[idx].fd = fd;
    Commands::queue_reply(&clients[idx], "220 Service ready for new user.\r\n");
    return 0;
}

void Server::handle_client_write(int pfd_idx)
{
    ftp_client_t *client = &clients[pfd_idx];

    if (client->write_buf.empty())
        return;
    ssize_t n = write(client->fd, client->write_buf.data(), client->write_buf.size());
    if (n <= 0) {
        remove_pfd(client->fd);
        return;
    }
    client->write_buf.erase(0, n);
    if (client->write_buf.empty() && client->disconnect)
        remove_pfd(client->fd);
}

void Server::handle_client_read(int pfd_idx)
{
    ftp_client_t *client = &clients[pfd_idx];
    char temp[4096];
    ssize_t n = read(client->fd, temp, sizeof(temp));

    if (n <= 0) {
        remove_pfd(client->fd);
        return;
    }
    client->read_buf.append(temp, n);
    size_t pos = client->read_buf.find("\r\n");
    while (pos != std::string::npos && !client->disconnect) {
        std::string line = client->read_buf.substr(0, pos);
        client->read_buf.erase(0, pos + 2);
        Commands::parse_command(this, pfd_idx, line);
        pos = client->read_buf.find("\r\n");
    }
}

void Server::handle_event(int i)
{
    int fd = pfds[i].fd;
    size_t before = pfds.size();

    if (pfds[i].revents & (POLLERR | POLLHUP | POLLNVAL)) {
        remove_pfd(fd);
        return;
    }
    if (fd == listen_fd) {
        if (pfds[i].revents & POLLIN)
            accept_client();
        return;
    }
    if (pfds[i].revents & POLLOUT) {
        handle_client_write(i);
        if (pfds.size() < before)
            return;
    }
    if (pfds[i].revents & POLLIN)
        handle_client_read(i);
}

int Server::process_events()
{
    size_t i = 0;

    while (i < pfds.size()) {
        size_t before = pfds.size();
        handle_event(i);
        if (pfds.size() < before)
            continue;
        i++;
    }
    return 0;
}
