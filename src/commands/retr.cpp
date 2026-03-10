/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** retr.cpp - RETR command handler
*/

#include "MyFtp.hpp"

static void child_retr(ftp_client_t *cl, int file_fd)
{
    int data_fd = open_data_connection(cl);
    char buf[4096];
    ssize_t n = 0;

    if (data_fd < 0) {
        close(file_fd);
        _exit(1);
    }
    while ((n = read(file_fd, buf, sizeof(buf))) > 0)
        write(data_fd, buf, n);
    close(file_fd);
    close(data_fd);
    _exit(0);
}

int Commands::cmd_retr(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];

    if (args.empty()) {
        Commands::queue_reply(cl,
            "501 Syntax error in parameters or arguments.\r\n");
        return 0;
    }
    if (!cl->data_ready) {
        Commands::queue_reply(cl, "425 Use PORT or PASV first.\r\n");
        return 0;
    }
    std::string resolved = resolve_path(srv->conf.home_path, cl->cwd, args);
    if (resolved.empty()) {
        Commands::queue_reply(cl, "550 Failed to open file.\r\n");
        cl->data_ready = false;
        clean_data_fds(cl);
        return 0;
    }
    int file_fd = open(resolved.c_str(), O_RDONLY);
    if (file_fd < 0) {
        Commands::queue_reply(cl, "550 Failed to open file.\r\n");
        cl->data_ready = false;
        clean_data_fds(cl);
        return 0;
    }
    Commands::queue_reply(cl,
        "150 Opening BINARY mode data connection.\r\n");
    pid_t pid = fork();
    if (pid == -1) {
        close(file_fd);
        Commands::queue_reply(cl,
            "451 Requested action aborted: local error.\r\n");
        cl->data_ready = false;
        clean_data_fds(cl);
        return 0;
    }
    if (pid == 0)
        child_retr(cl, file_fd);
    close(file_fd);
    clean_data_fds(cl);
    cl->transfer_pid = pid;
    cl->data_ready = false;
    return 0;
}
