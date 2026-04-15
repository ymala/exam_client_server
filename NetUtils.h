//
// Created by Yulia Mala on 15.04.2026.
//

#ifndef NETUTILS_H
#define NETUTILS_H
#include "Tag.h"
#include <sys/endian.h>

namespace  NetUtils {

    inline bool read_full(int socket_fd, void* buf, size_t target_size) {
        char* ptr = static_cast<char*>(buf);
        size_t total_read = 0;

        while (total_read < target_size) {
            ssize_t res = recv(socket_fd, ptr + total_read, target_size - total_read, 0);
            if (res <= 0) {
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    perror("Timeout: the other side is unresponsive");
                } else {
                    perror("Error when reading data");
                }
                return false;
            }
            total_read += res;
        }
        return true;
    }


    inline bool read_tag(int socket_fd, Tag &out_tag) {
        uint8_t tag;
        if (!read_full(socket_fd, &tag, 1)) return false;
        out_tag = static_cast<Tag>(tag);
        return true;
    }


    inline bool write_full(int socket_fd, const void *buf, size_t target_size) {
        const char *ptr = static_cast<const char*>(buf);
        size_t total_write = 0;

        while (total_write < target_size) {
            ssize_t res = send(socket_fd, ptr + total_write, target_size - total_write, 0);
            if (res <= 0) {
                if (errno == EAGAIN || errno == EWOULDBLOCK) {
                    perror("Timeout: the other side is unresponsive");
                } else {
                    perror("Error when writing data");
                }
                return false;
            }
            total_write += res;
        }
        return true;
    }


    inline bool send_tag(int socket_fd, Tag tag) {
        if (!write_full(socket_fd, &tag, 1)) return false;
        return true;
    }


    inline bool read_int64(int socket_fd, uint64_t &out_int) {
        uint64_t num;
        if (!read_full(socket_fd, &num, 8)) return false;
        out_int = be64toh(num);
        return true;
    }


    inline bool send_int64(int socket_fd, uint64_t num) {
        uint64_t net_num = htobe64(num);
        if (!write_full(socket_fd, &net_num, 8)) return false;
        return true;
    }


    inline bool send_string_and_len_4_b(int socket_fd, const std::string &str) {
        uint32_t len = htobe32(str.length());
        if (!write_full(socket_fd, &len, 4)) return false;
        if (!write_full(socket_fd, str.data(), str.length())) return false;
        return true;
    }


    inline bool read_string_and_len_4_b(int socket_fd, std::string &out_str) {
        uint32_t len;
        if (!read_full(socket_fd, &len, 4)) return false;
        len = be32toh(len);

        out_str.resize(len);
        if (!read_full(socket_fd, out_str.data(), len)) return false;
        return true;
    }


    inline bool send_int32(int socket_fd, uint32_t num) {
        uint32_t net_num = htobe32(num);
        if (!write_full(socket_fd, &net_num, 4)) return false;
        return true;
    }

}

#endif //NETUTILS_H
