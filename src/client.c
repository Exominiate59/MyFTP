/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Client.c
*/

#include "my_ftp.h"

// fonction pour supprimer un pollfd
int remove_pfd(ftp_server_t *srv, int fd)
{
    for (int i = 0; i < srv->pfds_len; i++) {
        if (srv->pfds[i].fd == fd) {
            close(fd);
            srv->pfds[i] = srv->pfds[srv->pfds_len - 1];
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
    int fd = 0;

    fd = accept(srv->listen_fd, (struct sockaddr *)&addr, &len);
    if (fd == -1) {
        perror("accept");
        return -1;
    }
    write(fd, "220 Welcome to my FTP server\r\n",
        strlen("220 Welcome to my FTP server\r\n"));
    printf("Client %s:%d connected\n", inet_ntoa(addr.sin_addr),
        ntohs(addr.sin_port));
    if (add_pfd(srv, fd) != 0) {
        close(fd);
        return -1;
    }
    return 0;
}

// fonction pour gérer les événements sur les sockets
int handle_event(ftp_server_t *srv, int i)
{
    int fd = srv->pfds[i].fd;

    if (srv->pfds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
        return remove_pfd(srv, fd);
    if ((srv->pfds[i].revents & POLLIN) && (fd == srv->listen_fd))
        return accept_client(srv);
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
        if (srv->pfds_len == before)
            i++;
    }
    return 0;
}
