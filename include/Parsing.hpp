/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Parsing.hpp
*/

#ifndef PARSING_HPP
    #define PARSING_HPP

    #include <string>
    #include <sys/stat.h>

class Parsing {
    public:
        static bool validate_port(const std::string &port);
        static bool validate_path(const std::string &path);
};

#endif
