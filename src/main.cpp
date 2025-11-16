#include <iostream>
#include <string>
#include <memory>
#include "Client.h"
#include "CommandHandler.h"

int main() {
    std::string UserId;

    std::cout << "Enter UserId";
    std::cin >> UserId;
    std::string discard;
    std::getline(std::cin, discard); // 清除剩余换行

    std::shared_ptr<Client> client = std::make_shared<Client>("127.0.0.1", 20008, UserId);
    CommandHandler commandHandler(client);

    std::string command;
    while (true) {
        std::cout << "Enter command (join, send, leave, exit): ";
        if (!std::getline(std::cin, command)) break;
        if (command.empty()) continue;

        if (command == "exit") {
            break;
        }

        commandHandler.executeCommand(command);
    }

    return 0;
}