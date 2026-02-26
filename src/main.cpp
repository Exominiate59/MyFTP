/*
** EPITECH PROJECT, 2025
** Network
** File description:
** main.cpp
*/

#include <iostream>
#include "MyFtp.hpp"

bool validate_path(const char *path)
{
    struct stat sb;

    if (path == nullptr || path[0] == '\0')
        return false;
    if (stat(path, &sb) != 0)
        return false;
    return S_ISDIR(sb.st_mode);
}

bool validate_port(const char *port)
{
    long value = 0;
    char *end = nullptr;

    if (port == nullptr || port[0] == '\0')
        return false;
    if (std::strlen(port) > 5)
        return false;
    for (size_t i = 0; port[i] != '\0'; ++i) {
        if (!std::isdigit(static_cast<unsigned char>(port[i])))
            return false;
    }
    value = std::strtol(port, &end, 10);
    if (end == nullptr || *end != '\0')
        return false;
    return (value > 0 && value < 65536);
}

static int print_help(void)
{
    std::cout << "USAGE: ./myftp port path" << std::endl;
    std::cout << "\tport is the port number on which the server socket listens"
        << std::endl;
    std::cout << "\tpath is the path to the home directory for the "
        "Anonymous user" << std::endl;
    return 0;
}

static int fail(const char *msg)
{
    std::cout << msg << std::endl;
    return 84;
}

int run_ftp_server(ftp_server_t *server, ftp_config_t *conf)
{
    if (ftp_server_init(server, conf) != 0)
        return fail("Failed to init server");
    if (ftp_server_run(server) != 0) {
        ftp_server_destroy(server);
        return fail("Server stopped with error");
    }
    return 0;
}

int main(int ac, char **av)
{
    ftp_server_t server;
    ftp_config_t conf;

    if (ac == 2 && std::strcmp(av[1], "-help") == 0)
        return print_help();
    if (ac != 3)
        return fail("USAGE: ./myftp port path");
    if (!validate_port(av[1]))
        return fail("Invalid port");
    if (!validate_path(av[2]))
        return fail("Invalid path");
    conf.port = std::atoi(av[1]);
    conf.home_path = av[2];
    std::cout << "Server would start here with port " << conf.port
        << " and home path " << av[2] << std::endl;
    if (run_ftp_server(&server, &conf) != 0)
        return 84;
    ftp_server_destroy(&server);
    return 0;
}
