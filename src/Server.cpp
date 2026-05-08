#include "Server.h"
#include <vector>
#include <cstdint>
#include <cstring>
#include <iostream>

Server::Server(const std::string& address, int port)
    : address_(address), port_(port), socket_(-1)
{
#ifdef _WIN32
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);
#endif
}

bool Server::connect() {
    socket_ = (int)::socket(AF_INET, SOCK_STREAM, 0);
    if (socket_ < 0)
        throw std::runtime_error("Server: echec creation socket");

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port   = htons((u_short)port_);
    inet_pton(AF_INET, address_.c_str(), &addr.sin_addr);

    if (::connect(socket_, (sockaddr*)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("Server: echec connexion");

    std::cout << "Connecte a " << address_ << ":" << port_ << std::endl;
    return true;
}

int Server::listenAndAccept() {
    // Socket d'écoute séparé
    int listenSock = (int)::socket(AF_INET, SOCK_STREAM, 0);
    if (listenSock < 0)
        throw std::runtime_error("Server: echec creation listenSock");

    int opt = 1;
    setsockopt(listenSock, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    sockaddr_in addr{};
    addr.sin_family      = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port        = htons((u_short)port_);

    if (bind(listenSock, (sockaddr*)&addr, sizeof(addr)) < 0)
        throw std::runtime_error("Server: echec bind");

    if (listen(listenSock, 1) < 0)
        throw std::runtime_error("Server: echec listen");

    std::cout << "En attente de connexion sur le port " << port_ << "..." << std::endl;

    sockaddr_in clientAddr{};
    socklen_t clientLen = sizeof(clientAddr);

    // socket_ reçoit le socket client
    socket_ = (int)::accept(listenSock, (sockaddr*)&clientAddr, &clientLen);

    if (socket_ < 0)
        throw std::runtime_error("Server: echec accept");

    std::cout << "Client connecte ! Socket=" << socket_ << std::endl;

#ifdef _WIN32
    closesocket(listenSock);
#else
    close(listenSock);
#endif

    return socket_;
}

void Server::sendBytes(int sock, const std::vector<uint8_t>& data) {
    uint32_t size = htonl((u_long)data.size());
    ::send(sock, (char*)&size, 4, 0);
    ::send(sock, (char*)data.data(), (int)data.size(), 0);
}

std::vector<uint8_t> Server::receiveBytes(int sock) {
    uint32_t size = 0;
    int totalRead = 0;
    while (totalRead < 4) {
        int n = ::recv(sock, (char*)&size + totalRead, 4 - totalRead, 0);
        if (n <= 0) throw std::runtime_error("Server: connexion perdue (taille)");
        totalRead += n;
    }
    size = ntohl(size);

    if (size == 0) return {};

    std::vector<uint8_t> buffer(size);
    int received = 0;
    while (received < (int)size) {
        int n = ::recv(sock, (char*)buffer.data() + received, size - received, 0);
        if (n <= 0) throw std::runtime_error("Server: connexion perdue (data)");
        received += n;
    }
    return buffer;
}

Server::~Server() {
    if (socket_ >= 0) {
#ifdef _WIN32
        closesocket(socket_);
        WSACleanup();
#else
        close(socket_);
#endif
    }
}