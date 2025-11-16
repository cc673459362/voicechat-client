#include "CommandHandler.h"
#include "Client.h"
#include <iostream>
#include <sstream>

CommandHandler::CommandHandler(std::shared_ptr<Client> client) : client(client) {}

void CommandHandler::executeCommand(const std::string& command) {
    std::istringstream iss(command);
    std::string action;
    iss >> action;
    std::cout<<"Executing command: " << action << std::endl;
    if (action == "join") {
        uint64_t roomId;
        if (!(iss >> roomId)) {
            std::cout << "Room ID not provided. Enter room id: ";
            std::string line;
            // 读取整行，避免混合使用 >> 与 getline 导致的残留换行问题
            if (!std::getline(std::cin, line) || line.empty()) {
                std::cerr << "Invalid room id\n";
                return;
            }
            // 去掉前后空白
            size_t i = 0, j = line.size();
            while (i < j && isspace((unsigned char)line[i])) ++i;
            while (j > i && isspace((unsigned char)line[j-1])) --j;
            if (i >= j) {
                std::cerr << "Invalid room id\n";
                return;
            }
            std::string trimmed = line.substr(i, j - i);
            try {
                roomId = static_cast<uint64_t>(std::stoull(trimmed));
            } catch (const std::exception&) {
                std::cerr << "Invalid room id\n";
                return;
            }
        }
        client->joinRoom(roomId);
    } else if (action == "send") {
        std::string message;
        std::getline(iss >> std::ws, message);
        if (message.empty()) {
            std::cout << "Enter message: ";
            if (!std::getline(std::cin, message)) {
                std::cerr << "Failed to read message\n";
                return;
            }
        }
        client->sendData(message.c_str(), message.size());
    } else if (action == "leave") {
        client->leaveRoom();
    } else if (action == "exit") {
        std::cout << "Exiting client." << std::endl;
        exit(0);
    } else {
        std::cerr << "Unknown command: " << action << std::endl;
    }
}