//
// Created by Yulia Mala on 15.04.2026.
//

#include "Client.h"
#include <iostream>
#include <netdb.h>
#include <unistd.h>

#include "NetUtils.h"
#include "Tag.h"

Client::Client() {
    connect_to_server();
    std::cout << "Connected to server" << std::endl;
    register_on_server();
    std::cout << "Token: " << token << std::endl;
}



void Client::connect_to_server() {
    struct addrinfo hints{}, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;       // Тільки IPv4
    hints.ai_socktype = SOCK_STREAM; // TCP

    std::string port_str = std::to_string(server_port);

    // Отримуємо адресу (резолвимо домен)
    int status = getaddrinfo(server_ip.data(), port_str.c_str(), &hints, &res);
    if (status != 0) {
        fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
        return;
    }

    socket_fd = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (socket_fd == -1) {
        perror("Error creating socket");
        freeaddrinfo(res);
        return;
    }

    if (connect(socket_fd, res->ai_addr, res->ai_addrlen) == -1) {
        fprintf(stderr, "Connect failed: %s\n", strerror(errno));
        close(socket_fd);
        socket_fd = -1;
    }

    freeaddrinfo(res);
}


void Client::register_on_server() {
    std::string name = "Yulia";
    std::string surname = "Mala";

    NetUtils::send_tag(socket_fd, REGIS);

    NetUtils::send_tag(socket_fd, NAME);
    NetUtils::send_string_and_len_4_b(socket_fd, name);

    NetUtils::send_tag(socket_fd, SURNAME);
    NetUtils::send_string_and_len_4_b(socket_fd, surname);

    NetUtils::send_tag(socket_fd, SEND_VARIANT);
    NetUtils::send_int32(socket_fd, 1);
    NetUtils::send_tag(socket_fd, MY_VARIANT);

    Tag tag;
    NetUtils::read_tag(socket_fd, tag);
    NetUtils::read_int64(socket_fd, token);
    close_connection();

}




void Client::exam_loop() {
    connect_to_server();
    pinger_thread = std::thread(&Client::ping_loop, this);

    NetUtils::send_tag(socket_fd, START);
    NetUtils::send_int64(socket_fd, token);

    Tag tag_in;
    Tag tag_out;
    std::string question;
    std::string answer;

    for (int i = 0; i < 10; ++i) {
        NetUtils::read_tag(socket_fd, tag_in);
        NetUtils::read_string_and_len_4_b(socket_fd, question);

        std::cout << question << std::endl;

        if (!std::getline(std::cin, answer)) break;

        tag_out = static_cast<Tag>(static_cast<uint8_t>(tag_in) + 0x10);

        {
            std::lock_guard lock_sock(send_mutex);
            NetUtils::send_tag(socket_fd, tag_out);
            NetUtils::send_string_and_len_4_b(socket_fd, answer);
        }

    }
    NetUtils::read_tag(socket_fd, tag_in);
    NetUtils::read_string_and_len_4_b(socket_fd, question);
    std::cout << question << std::endl;
    is_running = false;
}



void Client::ping_loop() {
    while (is_running) {
        sleep(2);

        {
            std::lock_guard lock_sock(send_mutex);
            NetUtils::send_tag(socket_fd, PING);
            NetUtils::send_int64(socket_fd, token);
        }
    }
}



void Client::close_connection() {
    if (socket_fd == -1) return;
    close(socket_fd);
    socket_fd = -1;
}

Client::~Client() {
    close_connection();
    if (pinger_thread.joinable()) pinger_thread.join();
}