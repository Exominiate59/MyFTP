/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** commands.cpp - Command dispatch table and parsing
*/

#include "MyFtp.hpp"
#include <algorithm>

struct cmd_entry_t {
    std::string name;
    int (*handler)(Server *, int, const std::string &);
    bool need_login;
};

static const cmd_entry_t cmd_table[] = {
    { "USER", Commands::cmd_user, false },
    { "PASS", Commands::cmd_pass, false },
    { "QUIT", Commands::cmd_quit, false },
    { "NOOP", Commands::cmd_noop, false },
    { "CWD",  Commands::cmd_cwd,  true },
    { "CDUP", Commands::cmd_cdup, true },
    { "PWD",  Commands::cmd_pwd,  true },
    { "PASV", Commands::cmd_pasv, true },
    { "PORT", Commands::cmd_port, true },
    { "LIST", Commands::cmd_list, true },
    { "RETR", Commands::cmd_retr, true },
    { "STOR", Commands::cmd_stor, true },
    { "DELE", Commands::cmd_dele, true },
};

void Commands::queue_reply(ftp_client_t *client, const std::string &msg)
{
    client->write_buf += msg;
}

void Commands::parse_command(Server *srv, int pfd_idx,
    const std::string &line)
{
    ftp_client_t *client = &srv->clients[pfd_idx];
    std::string cmd;
    std::string args;

    size_t start = line.find_first_not_of(' ');
    if (start == std::string::npos) {
        Commands::queue_reply(client,
            "500 Syntax error, command unrecognized.\r\n");
        return;
    }
    size_t space = line.find(' ', start);
    if (space == std::string::npos) {
        cmd = line.substr(start);
    } else {
        cmd = line.substr(start, space - start);
        size_t args_start = line.find_first_not_of(' ', space);
        if (args_start != std::string::npos)
            args = line.substr(args_start);
    }
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);
    if (cmd.empty()) {
        Commands::queue_reply(client,
            "500 Syntax error, command unrecognized.\r\n");
        return;
    }
    for (const auto &entry : cmd_table) {
        if (cmd == entry.name) {
            if (entry.need_login && !client->logged_in) {
                Commands::queue_reply(client, "530 Not logged in.\r\n");
                return;
            }
            entry.handler(srv, pfd_idx, args);
            return;
        }
    }
    Commands::queue_reply(client,
        "500 Syntax error, command unrecognized.\r\n");
}
