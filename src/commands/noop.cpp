/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** noop.cpp - NOOP command handler
*/

#include "MyFtp.hpp"

int Commands::cmd_noop(Server *srv, int pfd_idx, const std::string &)
{
    Commands::queue_reply(&srv->clients[pfd_idx], "200 NOOP ok.\r\n");
    return 0;
}
