#pragma once
#include "KeyPair.h"
#include "CryptoEngine.h"
#include "AESCipher.h"
#include "Server.h"
#include "EncryptedMessage.h"
#include <memory>
#include <string>

class SecureChannel {
private:
    KeyPair localKeys_;
    std::unique_ptr<AESCipher> cipher_;
    Server& server_;
    int socket_;
    bool isListener_;

public:
    explicit SecureChannel(Server& server);

    void handshake(int sock, bool isListener);
    void sendMessage(const std::string& plaintext);
    std::string receiveMessage();
};