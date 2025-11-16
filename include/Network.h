#ifndef NETWORK_H
#define NETWORK_H

#include <string>
#include <cstring>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <iostream>

class Network {
public:
    Network(const std::string& serverIp, int serverPort);
    ~Network();

    bool connectToServer();
    void disconnect();
    ssize_t send(const char* data, size_t length);
    ssize_t receive(char* buffer, size_t length);

private:
    int sockfd;
    struct sockaddr_in serverAddr;
};

#endif // NETWORK_H