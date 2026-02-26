/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** client.cpp
*/

#include "MyFtp.hpp"

// fonction pour supprimer un pollfd (et garder clients[] aligné)
int remove_pfd(ftp_server_t *srv, int fd)
{
    int last = 0;

    for (int i = 0; i < srv->pfds_len; i++) {
        if (srv->pfds[i].fd == fd) {
            close(fd);
            last = srv->pfds_len - 1;
            srv->pfds[i] = srv->pfds[last];
            srv->clients[i] = srv->clients[last];
            srv->clients[last].fd = -1;
            srv->clients[last].len = 0;
            srv->pfds_len--;
            return 0;
        }
    }
    return -1;
}

// fonction pour accepter un nouveau client
int accept_client(ftp_server_t *srv)
{
    struct sockaddr_in addr;
    socklen_t len = sizeof(addr);
    int fd = accept(srv->listen_fd,
        reinterpret_cast<struct sockaddr *>(&addr), &len);
    int idx = 0;

    if (fd == -1) {
        perror("accept");
        return -1;
    }
    write(fd, "220 Welcome to my FTP server\r\n",
        std::strlen("220 Welcome to my FTP server\r\n"));
    if (add_pfd(srv, fd) != 0) {
        close(fd);
        return -1;
    }
    idx = srv->pfds_len - 1;
    srv->clients[idx].fd = fd;
    srv->clients[idx].len = 0;
    return 0;
}

// fonction pour gérer les événements sur les sockets
int handle_event(ftp_server_t *srv, int i)
{
    int fd = srv->pfds[i].fd;

    if (srv->pfds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
        return remove_pfd(srv, fd);
    if (!(srv->pfds[i].revents & POLLIN))
        return 0;
    if (fd == srv->listen_fd)
        return accept_client(srv);
    return handle_client_io(srv, i);
}

// fonction pour lire les données du client et parser les commandes
int handle_client_io(ftp_server_t *srv, int pfd_idx)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];
    int fd = srv->pfds[pfd_idx].fd;
    int n = 0;
    char *crlf = nullptr;
    char line[4096];
    int line_len = 0;

    n = read(fd, cl->buf + cl->len, sizeof(cl->buf) - cl->len - 1);
    if (n <= 0)
        return remove_pfd(srv, fd);
    cl->len += n;
    cl->buf[cl->len] = '\0';
    crlf = std::strstr(cl->buf, "\r\n");
    while (crlf != nullptr) {
        line_len = crlf - cl->buf;
        std::memcpy(line, cl->buf, line_len);
        line[line_len] = '\0';
        std::memmove(cl->buf, crlf + 2, cl->len - line_len - 2 + 1);
        cl->len -= (line_len + 2);
        if (parse_command(srv, pfd_idx, line) != 0)
            return 0;
        crlf = std::strstr(cl->buf, "\r\n");
    }
    return 0;
}

// fonction pour traiter les événements sur les sockets
int process_events(ftp_server_t *srv)
{
    int i = 0;
    int before = 0;

    while (i < srv->pfds_len) {
        before = srv->pfds_len;
        if (handle_event(srv, i) != 0)
            return -1;
        if (srv->pfds_len < before)
            continue;
        i++;
    }
    return 0;
}
