#include <iostream>
#include <cstring>
#include <memory>
#include <unistd.h>
#include <vector>
#include <arpa/inet.h>
#include <thread>
#include <chrono>
#include "Client.h"
#include "Network.h"
#include "protocol.h"

Client::Client(const std::string& serverIp, int serverPort, const std::string& userIdStr) : userId(0) {
    try {
        userId = static_cast<uint64_t>(std::stoull(userIdStr));
    } catch (const std::exception& e) {
        std::cerr << "Invalid userId '" << userIdStr << "': " << e.what() << " — using 0\n";
        userId = 0;
    }

    network = std::make_unique<Network>(serverIp, serverPort);
    // 尝试建立初始连接
    if (!network->connectToServer()) {
        std::cerr << "Warning: initial connect failed; will attempt reconnect on operations\n";
    }

    // 启动接收线程
    recvRunning.store(true);
    recvThread = std::thread([this]{ this->receiveLoop(); });
}

Client::~Client() {
    // 停止接收线程并 join
    recvRunning.store(false);
    if (recvThread.joinable()) {
        recvThread.join();
    }
    network->disconnect();
}

// helper: control 在最高位，type 在低7位
inline uint8_t make_header(bool control, uint8_t type) {
    return static_cast<uint8_t>((control ? 0x80 : 0x00) | (type & 0x7F));
}

// helper: 64-bit 主机/网络字节序转换
static inline uint64_t htonll(uint64_t x) {
    // 使用 htonl 组合实现，保证在大/小端均正确
    uint32_t hi = static_cast<uint32_t>(x >> 32);
    uint32_t lo = static_cast<uint32_t>(x & 0xFFFFFFFFULL);
    uint32_t hi_n = htonl(hi);
    uint32_t lo_n = htonl(lo);
    return (static_cast<uint64_t>(lo_n) << 32) | hi_n;
}
static inline uint64_t ntohll(uint64_t x) {
    uint32_t hi = static_cast<uint32_t>(x >> 32);
    uint32_t lo = static_cast<uint32_t>(x & 0xFFFFFFFFULL);
    uint32_t hi_h = ntohl(hi);
    uint32_t lo_h = ntohl(lo);
    return (static_cast<uint64_t>(lo_h) << 32) | hi_h;
}

void Client::joinRoom(uint64_t roomId) {
    uint8_t header = make_header(true, static_cast<uint8_t>(JOIN_ROOM)); // 0x80 | 1 => 0x81

    uint64_t room_net = htonll(roomId);
    uint64_t uid_net  = htonll(userId);

    std::vector<char> buf;
    buf.reserve(1 + 8 + 8);
    buf.push_back(static_cast<char>(header));
    buf.insert(buf.end(), reinterpret_cast<char*>(&room_net), reinterpret_cast<char*>(&room_net) + sizeof(room_net));
    buf.insert(buf.end(), reinterpret_cast<char*>(&uid_net),  reinterpret_cast<char*>(&uid_net)  + sizeof(uid_net));

    if (network->send(buf.data(), buf.size()) < 0) {
        std::cerr << "joinRoom: send failed, attempting reconnect...\n";
        network->disconnect();
        if (network->connectToServer()) {
            if (network->send(buf.data(), buf.size()) < 0) {
                std::cerr << "joinRoom: retry send failed\n";
                return;
            }
        } else {
            std::cerr << "joinRoom: reconnect failed\n";
            return;
        }
    }
    std::cout << "User " << userId << " joined room " << roomId << std::endl;
}

void Client::sendData(const char* data, size_t len) {
    // 语音包：control = 0，type = VOICE_DATA（低7位）
    uint8_t header = make_header(false, static_cast<uint8_t>(VOICE_DATA));

    std::vector<char> buf;
    buf.reserve(1 + len);
    buf.push_back(static_cast<char>(header));
    buf.insert(buf.end(), data, data + len);

    if (network->send(buf.data(), buf.size()) < 0) {
        std::cerr << "sendData: send failed, attempting reconnect...\n";
        network->disconnect();
        if (network->connectToServer()) {
            if (network->send(buf.data(), buf.size()) < 0) {
                std::cerr << "sendData: retry send failed\n";
                return;
            }
        } else {
            std::cerr << "sendData: reconnect failed\n";
            return;
        }
    }

    std::cout << "Sent data (" << len << " bytes)" << std::endl;
}

// 辅助：从 network 读取 len 字节，直到读满或出错
bool Client::readExact(char* buf, size_t len) {
    size_t total = 0;
    while (total < len && recvRunning.load()) {
        ssize_t n = network->receive(buf + total, len - total);
        if (n > 0) {
            total += static_cast<size_t>(n);
            continue;
        }
        if (n == 0) {
            // 对端关闭：短暂等待再重试（避免 busy loop）
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            return false;
        }
        // n < 0: error
        // network->receive 已打印 errno，短暂等待再重试或返回 false
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        return false;
    }
    return total == len;
}

// 接收线程循环：按协议读取 header，再读后续字段
void Client::receiveLoop() {
    // 直接循环读取网络数据并原样打印到 stdout（不做任何解析或处理）
    constexpr size_t BUF_SZ = 4096;
    std::vector<char> buf(BUF_SZ);

    while (recvRunning.load()) {
        ssize_t n = network->receive(buf.data(), buf.size());
        if (n > 0) {
            // 直接把原始字节写到 stdout
            std::cout.write(buf.data(), n);
            std::cout.flush();
            continue;
        }
        // n == 0 表示对端关闭连接或无数据，短暂等待后重试
        // n < 0 已由 Network::receive 打印错误信息，这里也短暂等待避免 busy loop
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

// 保留单次调用的 receiveData（按需使用）
void Client::receiveData() {
    char buffer[1024];
    ssize_t bytesReceived = network->receive(buffer, sizeof(buffer));
    if (bytesReceived > 0) {
        std::cout << "Received data: ";
        std::cout.write(buffer, bytesReceived);
        std::cout << "\n";
    }
}

// 修改：Leave 包也要附带控制头
void Client::leaveRoom() {
    uint8_t header = make_header(true, static_cast<uint8_t>(LEAVE_ROOM)); // 0x80 | LEAVE_ROOM
    uint64_t uid_net = htonll(userId);

    std::vector<char> buf;
    buf.reserve(1 + 8);
    buf.push_back(static_cast<char>(header));
    buf.insert(buf.end(), reinterpret_cast<char*>(&uid_net), reinterpret_cast<char*>(&uid_net) + sizeof(uid_net));

    if (network->send(buf.data(), buf.size()) < 0) {
        std::cerr << "leaveRoom: send failed, attempting reconnect...\n";
        network->disconnect();
        if (network->connectToServer()) {
            if (network->send(buf.data(), buf.size()) < 0) {
                std::cerr << "leaveRoom: retry send failed\n";
                return;
            }
        } else {
            std::cerr << "leaveRoom: reconnect failed\n";
            return;
        }
    }

    std::cout << "User " << userId << " left the room" << std::endl;
}