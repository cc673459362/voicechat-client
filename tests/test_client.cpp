#include <iostream>
#include <cassert>
#include "Client.h"
#include "Network.h"

void testCreateRoom(Client& client) {
    assert(client.createRoom(1) == true);
    std::cout << "testCreateRoom passed." << std::endl;
}

void testJoinRoom(Client& client) {
    assert(client.joinRoom(1) == true);
    std::cout << "testJoinRoom passed." << std::endl;
}

void testSendData(Client& client) {
    const char* message = "Hello, World!";
    assert(client.sendData(message, strlen(message)) == true);
    std::cout << "testSendData passed." << std::endl;
}

void testReceiveData(Client& client) {
    char buffer[1024];
    assert(client.receiveData(buffer, sizeof(buffer)) >= 0);
    std::cout << "testReceiveData passed." << std::endl;
}

void testLeaveRoom(Client& client) {
    assert(client.leaveRoom() == true);
    std::cout << "testLeaveRoom passed." << std::endl;
}

int main() {
    Client client;
    client.connectToServer("127.0.0.1", 20008);

    testCreateRoom(client);
    testJoinRoom(client);
    testSendData(client);
    testReceiveData(client);
    testLeaveRoom(client);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}