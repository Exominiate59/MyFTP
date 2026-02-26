/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Server.hpp
*/

#ifndef SERVER_HPP
    #define SERVER_HPP

    #include <cstdint>
    #include <cstdio>
    #include <cstdlib>
    #include <cstring>
    #include <cerrno>
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <poll.h>

    #include "Client.hpp"

typedef struct ftp_config_s {
    uint16_t port;
    char *home_path;
} ftp_config_t;

typedef struct ftp_server_s {
    ftp_config_t conf;

    int listen_fd;

    struct pollfd *pfds;
    int pfds_len;
    int pfds_cap;

    ftp_client_t *clients;
    int clients_len;
    int clients_cap;

    bool running;
} ftp_server_t;

int ftp_server_init(ftp_server_t *srv, const ftp_config_t *conf);
void ftp_server_destroy(ftp_server_t *srv);
int ftp_server_run(ftp_server_t *srv);

int add_pfd(ftp_server_t *srv, int fd);
int remove_pfd(ftp_server_t *srv, int fd);

int process_events(ftp_server_t *srv);
int handle_event(ftp_server_t *srv, int i);
int accept_client(ftp_server_t *srv);
int handle_client_io(ftp_server_t *srv, int pfd_idx);

#endif
