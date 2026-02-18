/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** MyFtp.h
*/

#ifndef MYFTP_H
    #define MYFTP_H

    #include <stdint.h>
    #include <stdbool.h>
    #include <stdio.h>
    #include <errno.h>
    #include <stdlib.h>
    #include <string.h>
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <poll.h>

typedef struct ftp_client_s {
    int fd;
    char buf[4096];
    int len;
} ftp_client_t;
typedef struct ftp_commands_s ftp_commands_t;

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

bool validate_port(const char *port);
bool validate_path(const char *path);

int ftp_server_init(ftp_server_t *srv, const ftp_config_t *conf);
void ftp_server_destroy(ftp_server_t *srv);
int ftp_server_run(ftp_server_t *srv);

int process_events(ftp_server_t *srv);
int handle_event(ftp_server_t *srv, int i);
int accept_client(ftp_server_t *srv);

int add_pfd(ftp_server_t *srv, int fd);

#endif
