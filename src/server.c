/*
** EPITECH PROJECT, 2025
** Network
** File description:
** server.c
*/

#include "my_ftp.h"

// fonction pour agrandir le tableau des pollfd
static int grow_pfds(ftp_server_t *srv)
{
    struct pollfd *tmp;
    int new_cap = 0;

    new_cap = (srv->pfds_cap == 0) ? 8 : srv->pfds_cap * 2;
    tmp = realloc(srv->pfds, sizeof(struct pollfd) * new_cap);
    if (!tmp)
        return -1;
    srv->pfds = tmp;
    srv->pfds_cap = new_cap;
    return 0;
}

// fonction pour ajouter un nouveau pollfd
int add_pfd(ftp_server_t *srv, int fd)
{
    if (srv->pfds_len >= srv->pfds_cap)
        if (grow_pfds(srv) != 0)
            return -1;
    srv->pfds[srv->pfds_len].fd = fd;
    srv->pfds[srv->pfds_len].events = POLLIN;
    srv->pfds[srv->pfds_len].revents = 0;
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

// fonction pour définir l'option SO_REUSEADDR->permet de réutiliser
// l'adresse,SOL_SOCKET->niveau de la socket
static int set_reuse(int fd)
{
    int opt = 1;

    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return -1;
    }
    return 0;
}

// fonction pour lier le socket à l'adresse,
// htons->convertit l'entier en ordre d'octets réseau
static int bind_socket(ftp_server_t *srv)
{
    struct sockaddr_in addr;

    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = htonl(INADDR_ANY);
    addr.sin_port = htons(srv->conf.port);
    if (bind(srv->listen_fd,
        (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return -1;
    }
    return 0;
}

// fonction pour écouter les connexions entrantes,
// SOMAXCONN->taille de la file d'attente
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

    while (1) {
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
    memset(srv, 0, sizeof(*srv));
    srv->conf = *conf;
    srv->listen_fd = -1;
    return setup_socket(srv);
}

// fonction de destruction du serveur
void ftp_server_destroy(ftp_server_t *srv)
{
    int i = 0;

    while (i < srv->pfds_len) {
        close(srv->pfds[i].fd);
        i++;
    }
    free(srv->pfds);
}
