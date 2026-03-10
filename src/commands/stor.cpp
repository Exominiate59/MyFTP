/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** stor.cpp - STOR command handler
*/

#include "MyFtp.hpp"

static void child_stor(ftp_client_t *cl, const std::string &path)
{
    int data_fd = open_data_connection(cl);
    char buf[4096];
    ssize_t n = 0;

    if (data_fd < 0)
        _exit(1);
    int file_fd = open(path.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file_fd < 0) {
        close(data_fd);
        _exit(1);
    }
    while ((n = read(data_fd, buf, sizeof(buf))) > 0)
        write(file_fd, buf, n);
    close(file_fd);
    close(data_fd);
    _exit(0);
}

int Commands::cmd_stor(Server *srv, int pfd_idx, const std::string &args)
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
        Commands::queue_reply(cl,
            "553 Requested action not taken.\r\n");
        cl->data_ready = false;
        clean_data_fds(cl);
        return 0;
    }
    Commands::queue_reply(cl, "150 Ok to send data.\r\n");
    pid_t pid = fork();
    if (pid == -1) {
        Commands::queue_reply(cl,
            "451 Requested action aborted: local error.\r\n");
        cl->data_ready = false;
        clean_data_fds(cl);
        return 0;
    }
    if (pid == 0)
        child_stor(cl, resolved);
    clean_data_fds(cl);
    cl->transfer_pid = pid;
    cl->data_ready = false;
    return 0;
}
