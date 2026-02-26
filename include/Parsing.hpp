/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Parsing.hpp
*/

#ifndef PARSING_HPP
    #define PARSING_HPP

    #include <cctype>
    #include <cstring>
    #include <cstdlib>
    #include <cstdint>
    #include <sys/types.h>
    #include <sys/stat.h>

bool validate_port(const char *port);
bool validate_path(const char *path);

#endif
