/*
** EPITECH PROJECT, 2025
** Network
** File description:
** help.cpp - HELP command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_help(Server *srv, int pfd_idx, const std::string &)
{
    Commands::queue_reply(&srv->clients[pfd_idx], "214 Commands supported:\r\n");
    Commands::queue_reply(&srv->clients[pfd_idx], "\tUSER\n\tPASS\n\tQUIT\n\tNOOP\n\tCWD\n\t");
    Commands::queue_reply(&srv->clients[pfd_idx], "CDUP\n\tPWD\n\tPASV\n\tPORT\n\tLIST\n\tRETR\n\tSTOR\n\tDELE\n\tHELP\r\n");
    return 0;
}
