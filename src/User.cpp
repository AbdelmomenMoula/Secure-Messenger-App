#include "User.h"
#include <iostream>

User::User(const std::string& userId, const std::string& address, int port)
    : userId_(userId), server_(address, port), channel_(server_) {}

void User::connect() {
    server_.connect();
    int sock = server_.getSocket();
    std::cout << "Socket connecte : " << sock << std::endl;
    channel_.handshake(sock, false);
}

void User::listen() {
    int sock = server_.listenAndAccept();
    std::cout << "Socket accepte : " << sock << std::endl;
    channel_.handshake(sock, true);
}

void User::sendMessage(const std::string& msg) {
    channel_.sendMessage(msg);
}

std::string User::receiveMessage() {
    return channel_.receiveMessage();
}