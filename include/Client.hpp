/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Client.hpp
*/

#ifndef CLIENT_HPP
    #define CLIENT_HPP

    #include <cstdint>
    #include <cstring>

typedef struct ftp_client_s {
    int fd;
    char buf[4096];
    int len;
} ftp_client_t;

#endif
