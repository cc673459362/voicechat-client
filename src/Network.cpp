#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <signal.h>
#include <errno.h>
#include "Network.h"

Network::Network(const std::string& serverIp, int serverPort) {
    // 忽略 SIGPIPE，避免向已关闭 socket 写时被直接终止
    signal(SIGPIPE, SIG_IGN);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(serverPort);
    inet_pton(AF_INET, serverIp.c_str(), &serverAddr.sin_addr);
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        // 不直接 exit，让调用者处理（更利于调试）
        sockfd = -1;
    }
}

Network::~Network() {
    if (sockfd >= 0) close(sockfd);
    sockfd = -1;
}

bool Network::connectToServer() {
    if (sockfd < 0) {
        std::cerr << "connectToServer: invalid socket\n";
        return false;
    }
    if (connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        int e = errno;
        std::cerr << "Connection to server failed: errno=" << e << " (" << strerror(e) << ")\n";
        return false;
    }
    return true;
}

void Network::disconnect() {
    if (sockfd >= 0) {
        close(sockfd);
        sockfd = -1;
    }
}

ssize_t Network::send(const char* data, size_t len) {
    if (sockfd < 0) {
        std::cerr << "send: invalid socket\n";
        return -1;
    }
    // 使用 MSG_NOSIGNAL 避免触发 SIGPIPE（已忽略 SIGPIPE 作为双重保险）
    ssize_t n = ::send(sockfd, data, len, MSG_NOSIGNAL);
    if (n < 0) {
        int e = errno;
        std::cerr << "send() failed: errno=" << e << " (" << strerror(e) << ")\n";
    }
    return n;
}

ssize_t Network::receive(char* buffer, size_t len) {
    if (sockfd < 0) {
        std::cerr << "receive: invalid socket\n";
        return -1;
    }
    ssize_t n = recv(sockfd, buffer, len, 0);
    if (n < 0) {
        int e = errno;
        std::cerr << "recv() failed: errno=" << e << " (" << strerror(e) << ")\n";
    }
    return n;
}

