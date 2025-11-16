#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H

#include <string>
#include "Client.h"

class CommandHandler {
public:
    CommandHandler(std::shared_ptr<Client> client);
    void executeCommand(const std::string& command);

private:
    std::shared_ptr<Client> client;
};

#endif // COMMANDHANDLER_H