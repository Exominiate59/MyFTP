/*
** EPITECH PROJECT, 2025
** G-NWP-400-LIL-4-1-myftp-15
** File description:
** utils.cpp - Path resolution and data connection utilities
*/

#include "MyFtp.hpp"
#include <climits>
#include <cstdlib>

std::string resolve_path(const std::string &root, const std::string &cwd, const std::string &rel_path)
{
    std::string combined;
    char resolved[PATH_MAX];
    char resolved_root[PATH_MAX];

    if (rel_path[0] == '/')
        combined = root + rel_path;
    else if (cwd == "/")
        combined = root + "/" + rel_path;
    else
        combined = root + cwd + "/" + rel_path;
    if (realpath(root.c_str(), resolved_root) == nullptr)
        return "";
    std::string root_str(resolved_root);
    if (realpath(combined.c_str(), resolved) != nullptr) {
        std::string res(resolved);
        if (res.substr(0, root_str.size()) != root_str)
            return "";
        if (res.size() > root_str.size() && res[root_str.size()] != '/')
            return "";
        return res;
    }
    size_t last_slash = combined.rfind('/');
    if (last_slash == std::string::npos)
        return "";
    std::string parent = combined.substr(0, last_slash);
    std::string filename = combined.substr(last_slash + 1);
    if (realpath(parent.c_str(), resolved) == nullptr)
        return "";
    std::string res(resolved);
    if (res.substr(0, root_str.size()) != root_str)
        return "";
    if (res.size() > root_str.size() && res[root_str.size()] != '/')
        return "";
    return res + "/" + filename;
}

std::string get_ftp_path(const std::string &root,
    const std::string &resolved)
{
    char resolved_root[PATH_MAX];

    if (realpath(root.c_str(), resolved_root) == nullptr)
        return "/";
    std::string root_str(resolved_root);
    if (resolved.substr(0, root_str.size()) != root_str)
        return "/";
    if (resolved.size() == root_str.size())
        return "/";
    if (resolved[root_str.size()] != '/')
        return "/";
    return resolved.substr(root_str.size());
}

int open_data_connection(ftp_client_t *cl)
{
    int data_fd = -1;
    struct sockaddr_in addr = {};
    socklen_t len = sizeof(addr);

    if (cl->pasv_mode) {
        data_fd = accept(cl->pasv_listen_fd,
            (struct sockaddr *)&addr, &len);
        close(cl->pasv_listen_fd);
        cl->pasv_listen_fd = -1;
    } else {
        addr.sin_family = AF_INET;
        addr.sin_addr.s_addr = cl->port_addr;
        addr.sin_port = htons(cl->port_port);
        data_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (data_fd < 0)
            return -1;
        if (connect(data_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
            close(data_fd);
            return -1;
        }
    }
    return data_fd;
}

void clean_data_fds(ftp_client_t *cl)
{
    if (cl->pasv_listen_fd >= 0) {
        close(cl->pasv_listen_fd);
        cl->pasv_listen_fd = -1;
    }
}
