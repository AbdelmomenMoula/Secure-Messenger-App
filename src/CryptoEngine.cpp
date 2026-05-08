#include "CryptoEngine.h"
#include <openssl/kdf.h>

std::vector<uint8_t> CryptoEngine::computeSharedSecret(
    EVP_PKEY* localPrivate,
    EVP_PKEY* remotePub)
{
    EVP_PKEY_CTX* ctx = EVP_PKEY_CTX_new(localPrivate, nullptr);
    if (!ctx)
        throw std::runtime_error("CryptoEngine: echec creation contexte ECDH");

    if (EVP_PKEY_derive_init(ctx) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        throw std::runtime_error("CryptoEngine: echec derive_init");
    }

    if (EVP_PKEY_derive_set_peer(ctx, remotePub) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        throw std::runtime_error("CryptoEngine: echec set_peer");
    }

    size_t secretLen = 0;
    EVP_PKEY_derive(ctx, nullptr, &secretLen);

    std::vector<uint8_t> secret(secretLen);
    EVP_PKEY_derive(ctx, secret.data(), &secretLen);

    EVP_PKEY_CTX_free(ctx);
    return secret;
}

std::vector<uint8_t> CryptoEngine::deriveAESKey(
    const std::vector<uint8_t>& sharedSecret)
{
    std::vector<uint8_t> aesKey(32);

    EVP_PKEY_CTX* ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_HKDF, nullptr);
    if (!ctx)
        throw std::runtime_error("CryptoEngine: echec HKDF ctx");

    EVP_PKEY_derive_init(ctx);
    EVP_PKEY_CTX_set_hkdf_md(ctx, EVP_sha256());
    EVP_PKEY_CTX_set1_hkdf_key(ctx, sharedSecret.data(), (int)sharedSecret.size());

    // Pas de salt → OpenSSL utilise un salt nul par défaut (RFC 5869)
    const uint8_t info[] = "aes-gcm-key";
    EVP_PKEY_CTX_add1_hkdf_info(ctx, info, sizeof(info) - 1);

    size_t keyLen = 32;
    EVP_PKEY_derive(ctx, aesKey.data(), &keyLen);
    EVP_PKEY_CTX_free(ctx);

    return aesKey;
}