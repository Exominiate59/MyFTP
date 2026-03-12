/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Client.hpp
*/

#ifndef CLIENT_HPP
    #define CLIENT_HPP

    #include <string>
    #include <cstdint>
    #include <sys/types.h>

struct ftp_client_t {
    int fd = -1;

    std::string read_buf;
    std::string write_buf;
    std::string username;
    std::string cwd = "/";

    bool has_username = false;
    bool logged_in = false;
    bool disconnect = false;
    int pasv_listen_fd = -1;

    uint32_t port_addr = 0;
    uint16_t port_port = 0;

    bool pasv_mode = false;
    bool data_ready = false;

    pid_t transfer_pid = 0;
};

#endif
