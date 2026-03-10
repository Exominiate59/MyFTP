/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** list.cpp - LIST command handler
*/

#include "MyFtp.hpp"

static void child_list(ftp_client_t *cl, const std::string &path,
    const std::string &flags)
{
    int data_fd = open_data_connection(cl);

    if (data_fd < 0)
        _exit(1);
    dup2(data_fd, STDOUT_FILENO);
    dup2(data_fd, STDERR_FILENO);
    close(data_fd);
    if (!flags.empty())
        execlp("/bin/ls", "ls", flags.c_str(), path.c_str(), nullptr);
    else
        execlp("/bin/ls", "ls", "-l", path.c_str(), nullptr);
    _exit(1);
}

int Commands::cmd_list(Server *srv, int pfd_idx, const std::string &args)
{
    ftp_client_t *cl = &srv->clients[pfd_idx];
    std::string flags;
    std::string path_arg;

    if (!cl->data_ready) {
        Commands::queue_reply(cl, "425 Use PORT or PASV first.\r\n");
        return 0;
    }
    std::string remaining = args;
    if (!remaining.empty() && remaining[0] == '-') {
        size_t space_pos = remaining.find(' ');
        if (space_pos != std::string::npos) {
            flags = remaining.substr(0, space_pos);
            size_t path_start = remaining.find_first_not_of(' ', space_pos);
            if (path_start != std::string::npos)
                path_arg = remaining.substr(path_start);
        } else {
            flags = remaining;
        }
    } else {
        path_arg = remaining;
    }
    std::string resolved;
    if (!path_arg.empty()) {
        resolved = resolve_path(srv->conf.home_path, cl->cwd, path_arg);
        if (resolved.empty()) {
            Commands::queue_reply(cl, "550 Failed to open directory.\r\n");
            cl->data_ready = false;
            clean_data_fds(cl);
            return 0;
        }
    } else {
        resolved = resolve_path(srv->conf.home_path, cl->cwd, ".");
    }
    Commands::queue_reply(cl,
        "150 Here comes the directory listing.\r\n");
    pid_t pid = fork();
    if (pid == -1) {
        Commands::queue_reply(cl,
            "451 Requested action aborted: local error.\r\n");
        cl->data_ready = false;
        clean_data_fds(cl);
        return 0;
    }
    if (pid == 0)
        child_list(cl, resolved, flags);
    clean_data_fds(cl);
    cl->transfer_pid = pid;
    cl->data_ready = false;
    return 0;
}
