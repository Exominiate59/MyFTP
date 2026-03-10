/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Server.hpp
*/

#ifndef SERVER_HPP
    #define SERVER_HPP

    #include <cstdint>
    #include <string>
    #include <vector>
    #include <csignal>
    #include <stdexcept>
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    #include <sys/stat.h>
    #include <sys/wait.h>
    #include <netinet/in.h>
    #include <poll.h>
    #include <fcntl.h>

    #include "Client.hpp"

struct ftp_config_t {
    uint16_t port = 0;
    std::string home_path;
};

class Server {
    public:
        Server(const ftp_config_t &conf);
        ~Server();
        Server(const Server &) = delete;
        Server &operator=(const Server &) = delete;

        int run();
        int add_pfd(int fd);
        int remove_pfd(int fd);

        ftp_config_t conf;
        int listen_fd;
        std::vector<struct pollfd> pfds;
        std::vector<ftp_client_t> clients;

    private:
        int setup_socket();
        int process_events();
        void handle_event(int i);
        int accept_client();
        void handle_client_read(int pfd_idx);
        void handle_client_write(int pfd_idx);
        void reap_children();
};

#endif
