/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** Commands.hpp
*/

#ifndef COMMANDS_HPP
    #define COMMANDS_HPP

    #include "Server.hpp"

class Commands {
    public:
        static void parse_command(Server *srv, int pfd_idx, const std::string &line);
        static void queue_reply(ftp_client_t *cl, const std::string &msg);

        static int cmd_user(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_pass(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_quit(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_cwd(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_cdup(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_pwd(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_pasv(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_port(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_list(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_retr(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_stor(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_noop(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_dele(Server *srv, int pfd_idx, const std::string &args);
        static int cmd_help(Server *srv, int pfd_idx, const std::string &args);

};

#endif
