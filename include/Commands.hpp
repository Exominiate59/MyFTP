/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Commands.hpp
*/

#ifndef COMMANDS_HPP
    #define COMMANDS_HPP

    #include "Server.hpp"

int parse_command(ftp_server_t *srv, int pfd_idx, char *line);
int cmd_quit(ftp_server_t *srv, int pfd_idx, char *args);

#endif
