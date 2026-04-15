//
// Created by Yulia Mala on 15.04.2026.
//

#ifndef CLIENT_H
#define CLIENT_H
#include <mutex>
#include <thread>


class Client {
    std::atomic<bool> is_running = true;
    uint64_t token = 0;

    std::mutex send_mutex;

    int socket_fd = -1;
    std::string server_ip = "7.tcp.eu.ngrok.io";
    int server_port = 10652;

    void ping_loop();

    void connect_to_server();
    void close_connection();
    void register_on_server();

    std::thread pinger_thread;

public:
    void exam_loop();
    Client();
    ~Client();
};



#endif //CLIENT_H
