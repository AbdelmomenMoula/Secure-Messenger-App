#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <stdexcept>

#ifdef _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #pragma comment(lib, "ws2_32.lib")
#else
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <unistd.h>
#endif

/**
 * Classe gérant la connexion réseau TCP.
 * Le serveur relaie les messages chiffrés sans pouvoir les lire.
 */
class Server {
private:
    std::string address_;
    int port_;
    int socket_;

public:
    Server(const std::string& address, int port);

    bool connect();
    int listenAndAccept();

    void sendBytes(int sock, const std::vector<uint8_t>& data);
    std::vector<uint8_t> receiveBytes(int sock);

    int getSocket() const { return socket_; }

    ~Server();
};