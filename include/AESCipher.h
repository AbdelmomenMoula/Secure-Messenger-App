#pragma once
#include "EncryptedMessage.h"
#include <vector>
#include <cstdint>
#include <string>
#include <stdexcept>

/**
 * Chiffrement/déchiffrement AES-256-GCM.
 * Chaque appel à encrypt() génère un IV aléatoire unique.
 */
class AESCipher {
private:
    std::vector<uint8_t> key_;  // 32 bytes

public:
    explicit AESCipher(std::vector<uint8_t> key);

    /**
     * Chiffre un message texte.
     * Retourne {iv, ciphertext, authTag}.
     */
    EncryptedMessage encrypt(const std::string& plaintext);

    /**
     * Déchiffre un message.
     * Lève std::runtime_error si le authTag est invalide (message falsifié).
     */
    std::string decrypt(const EncryptedMessage& msg);
};