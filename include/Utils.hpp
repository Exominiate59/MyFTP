/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Utils.hpp
*/

#ifndef UTILS_HPP
    #define UTILS_HPP

    #include "Client.hpp"
    #include <string>

std::string resolve_path(const std::string &root, const std::string &cwd,
    const std::string &rel_path);
std::string get_ftp_path(const std::string &root,
    const std::string &resolved);
int open_data_connection(ftp_client_t *cl);
void clean_data_fds(ftp_client_t *cl);

#endif
