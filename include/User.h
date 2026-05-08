#pragma once
#include "SecureChannel.h"
#include "Server.h"
#include <string>

class User {
private:
    std::string userId_;
    Server server_;
    SecureChannel channel_;

public:
    User(const std::string& userId, const std::string& address, int port);

    /**
     * Mode client — se connecte à un pair qui écoute.
     */
    void connect();

    /**
     * Mode serveur — attend une connexion entrante.
     */
    void listen();

    void sendMessage(const std::string& msg);
    std::string receiveMessage();
};