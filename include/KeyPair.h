#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <openssl/evp.h>

/**
 * Classe représentant une paire de clés ECDH (courbe P-256).
 * 
 * - privateKey : scalaire secret, ne quitte JAMAIS l'appareil
 * - publicKey  : point sur la courbe, partagé librement
 */
class KeyPair {
private:
    EVP_PKEY* pkey_;  // Structure OpenSSL contenant les deux clés

public:
    /**
     * Constructeur — génère automatiquement une paire de clés P-256.
     * Lève std::runtime_error si la génération échoue.
     */
    KeyPair();

    /**
     * Retourne la clé publique sérialisée en bytes (format non compressé).
     * Ces bytes peuvent être envoyés librement sur le réseau.
     */
    std::vector<uint8_t> getPublicKeyBytes() const;

    /**
     * Reconstruit un EVP_PKEY* (clé publique) depuis des bytes reçus du réseau.
     * Utilisé pendant le handshake pour reconstruire la clé du pair.
     */
    static EVP_PKEY* publicKeyFromBytes(const std::vector<uint8_t>& bytes);

    /**
     * Retourne le pointeur brut OpenSSL — utilisé par CryptoEngine.
     */
    EVP_PKEY* raw() const;

    // Interdit la copie (EVP_PKEY ne se copie pas simplement)
    KeyPair(const KeyPair&)            = delete;
    KeyPair& operator=(const KeyPair&) = delete;

    ~KeyPair();
};