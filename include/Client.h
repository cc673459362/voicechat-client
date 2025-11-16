#ifndef CLIENT_H
#define CLIENT_H

#include <string>
#include <memory>
#include <thread>
#include <atomic>
#include "Network.h"
#include "protocol.h"

class Client {
public:
    Client(const std::string& serverIp, int serverPort, const std::string& userIdStr);
    ~Client();

    void joinRoom(uint64_t roomId);
    void sendData(const char* data, size_t len);
    void receiveData(); // 保留（可被动调用）
    void leaveRoom();

private:
    std::unique_ptr<Network> network;
    uint64_t currentRoomId;
    uint64_t userId;

    // 新增：接收线程
    std::thread recvThread;
    std::atomic_bool recvRunning{false};

    // 新增：接收循环与辅助
    void receiveLoop();
    bool readExact(char* buf, size_t len);
};

#endif // CLIENT_H