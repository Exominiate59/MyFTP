/*
** EPITECH PROJECT, 2025
** Network
** File description:
** server.cpp
*/

#include "MyFtp.hpp"

// fonction pour agrandir le tableau des pollfd lorsqu'il est plein
static int grow_pfds_client(ftp_server_t *srv)
{
    int new_cap = (srv->pfds_cap == 0) ? 8 : srv->pfds_cap * 2;
    struct pollfd *p_tmp = static_cast<struct pollfd *>(
        std::realloc(srv->pfds, sizeof(*srv->pfds) * new_cap));
    ftp_client_t *c_tmp = nullptr;

    if (!p_tmp)
        return -1;
    srv->pfds = p_tmp;
    c_tmp = static_cast<ftp_client_t *>(
        std::realloc(srv->clients, sizeof(*srv->clients) * new_cap));
    if (!c_tmp)
        return -1;
    for (int i = srv->clients_cap; i < new_cap; ++i) {
        c_tmp[i].fd = -1;
        c_tmp[i].len = 0;
    }
    srv->clients = c_tmp;
    srv->pfds_cap = new_cap;
    srv->clients_cap = new_cap;
    return 0;
}

// fonction pour ajouter un nouveau pollfd et un nouveau client
int add_pfd(ftp_server_t *srv, int fd)
{
    if (srv->pfds_len >= srv->pfds_cap)
        if (grow_pfds_client(srv) != 0)
            return -1;
    srv->pfds[srv->pfds_len].fd = fd;
    srv->pfds[srv->pfds_len].events = POLLIN;
    srv->pfds[srv->pfds_len].revents = 0;
    srv->clients[srv->pfds_len].fd = -1;
    srv->clients[srv->pfds_len].len = 0;
    srv->pfds_len++;
    return 0;
}

// fonction pour créer un nouveau socket, AF_INET->IPV4, SOCK_STREAM->TCP
static int create_socket(void)
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);

    if (fd == -1)
        perror("socket");
    return fd;
}

// fonction pour définir l'option SO_REUSEADDR
static int set_reuse(int fd)
{
    int opt = 1;

    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return -1;
    }
    return 0;
}

// fonction pour lier le socket à l'adresse
static int bind_socket(ftp_server_t *srv)
{
    struct sockaddr_in addr;

    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(srv->conf.port);
    if (bind(srv->listen_fd,
        reinterpret_cast<struct sockaddr *>(&addr), sizeof(addr)) == -1) {
        perror("bind");
        return -1;
    }
    return 0;
}

// fonction pour écouter les connexions entrantes
static int listen_socket(int fd)
{
    if (listen(fd, SOMAXCONN) == -1) {
        perror("listen");
        return -1;
    }
    return 0;
}

// fonction pour configurer le socket
static int setup_socket(ftp_server_t *srv)
{
    srv->listen_fd = create_socket();
    if (srv->listen_fd == -1)
        return -1;
    if (set_reuse(srv->listen_fd) != 0)
        return -1;
    if (bind_socket(srv) != 0)
        return -1;
    if (listen_socket(srv->listen_fd) != 0)
        return -1;
    return add_pfd(srv, srv->listen_fd);
}

// fonction pour exécuter le serveur
int ftp_server_run(ftp_server_t *srv)
{
    int ret = 0;

    while (true) {
        ret = poll(srv->pfds, srv->pfds_len, -1);
        if (ret == -1) {
            perror("poll");
            return -1;
        }
        if (process_events(srv) != 0)
            return -1;
    }
    return 0;
}

// fonction d'initialisation du serveur
int ftp_server_init(ftp_server_t *srv, const ftp_config_t *conf)
{
    std::memset(srv, 0, sizeof(*srv));
    srv->conf = *conf;
    srv->listen_fd = -1;
    return setup_socket(srv);
}

// fonction de destruction du serveur
void ftp_server_destroy(ftp_server_t *srv)
{
    for (int i = 0; i < srv->pfds_len; i++)
        close(srv->pfds[i].fd);
    std::free(srv->pfds);
    std::free(srv->clients);
}
