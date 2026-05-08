#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <openssl/evp.h>

/**
 * Moteur cryptographique — ECDH + HKDF
 * Toutes les méthodes sont statiques (pas d'état interne).
 */
class CryptoEngine {
public:
    /**
     * Calcule le secret partagé ECDH :
     *   S = ECDH(privLocal, pubRemote)
     * Retourne 32 bytes.
     */
    static std::vector<uint8_t> computeSharedSecret(
        EVP_PKEY* localPrivate,
        EVP_PKEY* remotePub
    );

    /**
     * Dérive une clé AES-256 depuis le secret partagé via HKDF-SHA256.
     * Retourne exactement 32 bytes.
     */
    static std::vector<uint8_t> deriveAESKey(
        const std::vector<uint8_t>& sharedSecret
    );
};