/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** main.cpp - Entry point
*/

#include <iostream>
#include <string>
#include <csignal>
#include "MyFtp.hpp"

static bool validate_path(const std::string &path)
{
    struct stat sb;

    return !path.empty() && stat(path.c_str(), &sb) == 0
        && S_ISDIR(sb.st_mode);
}

static bool validate_port(const std::string &port)
{
    if (port.empty() || port.size() > 5)
        return false;
    for (char c : port)
        if (c < '0' || c > '9')
            return false;
    int value = std::stoi(port);
    return value > 0 && value < 65536;
}

static int print_help()
{
    std::cout << "USAGE: ./myftp port path" << std::endl;
    std::cout << "\tport\tis the port number on which the server socket "
        "listens" << std::endl;
    std::cout << "\tpath\tis the path to the home directory for the "
        "Anonymous user" << std::endl;
    return 0;
}

int main(int ac, char **av)
{
    if (ac == 2 && std::string(av[1]) == "--help")
        return print_help();
    if (ac != 3) {
        std::cerr << "USAGE: ./myftp port path" << std::endl;
        return 84;
    }
    std::string port_str(av[1]);
    std::string path_str(av[2]);
    if (!validate_port(port_str) || !validate_path(path_str)) {
        std::cerr << "Invalid arguments" << std::endl;
        return 84;
    }
    signal(SIGPIPE, SIG_IGN);
    ftp_config_t conf;
    conf.port = static_cast<uint16_t>(std::stoi(port_str));
    conf.home_path = path_str;
    try {
        Server server(conf);
        return server.run() != 0 ? 84 : 0;
    } catch (...) {
        return 84;
    }
}
