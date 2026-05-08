#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>

/**
 * Structure représentant un message chiffré avec AES-256-GCM.
 * 
 * Format sérialisé (pour envoi sur le réseau) :
 * [4 bytes : taille ciphertext][12 bytes : iv][N bytes : ciphertext][16 bytes : authTag]
 */
struct EncryptedMessage {

    std::vector<uint8_t> iv;          // Nonce aléatoire — 12 bytes
    std::vector<uint8_t> ciphertext;  // Message chiffré — taille variable
    std::vector<uint8_t> authTag;     // Tag d'intégrité GCM — 16 bytes

    /**
     * Sérialise le message en un buffer binaire pour l'envoi réseau.
     */
    std::vector<uint8_t> serialize() const;

    /**
     * Reconstruit un EncryptedMessage depuis un buffer reçu du réseau.
     * Lève std::runtime_error si le buffer est invalide.
     */
    static EncryptedMessage deserialize(const std::vector<uint8_t>& data);
};