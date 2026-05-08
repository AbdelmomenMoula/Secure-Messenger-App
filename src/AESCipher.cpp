#include "AESCipher.h"
#include <openssl/evp.h>
#include <openssl/rand.h>

AESCipher::AESCipher(std::vector<uint8_t> key) : key_(std::move(key)) {
    if (key_.size() != 32)
        throw std::runtime_error("AESCipher: la cle doit faire 32 bytes");
}

EncryptedMessage AESCipher::encrypt(const std::string& plaintext) {
    EncryptedMessage out;

    // IV aléatoire unique pour CE message
    out.iv.resize(12);
    if (RAND_bytes(out.iv.data(), 12) != 1)
        throw std::runtime_error("AESCipher: echec generation IV");

    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();
    EVP_EncryptInit_ex(ctx, EVP_aes_256_gcm(),
                       nullptr, key_.data(), out.iv.data());

    out.ciphertext.resize(plaintext.size());
    int len = 0;
    EVP_EncryptUpdate(ctx,
        out.ciphertext.data(), &len,
        reinterpret_cast<const uint8_t*>(plaintext.data()),
        static_cast<int>(plaintext.size()));

    int finalLen = 0;
    EVP_EncryptFinal_ex(ctx, out.ciphertext.data() + len, &finalLen);

    out.authTag.resize(16);
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_GET_TAG, 16, out.authTag.data());

    EVP_CIPHER_CTX_free(ctx);
    return out;
}

std::string AESCipher::decrypt(const EncryptedMessage& msg) {
    EVP_CIPHER_CTX* ctx = EVP_CIPHER_CTX_new();

    EVP_DecryptInit_ex(ctx, EVP_aes_256_gcm(),
                       nullptr, key_.data(), msg.iv.data());

    std::vector<uint8_t> plaintext(msg.ciphertext.size());
    int len = 0;
    EVP_DecryptUpdate(ctx,
        plaintext.data(), &len,
        msg.ciphertext.data(),
        static_cast<int>(msg.ciphertext.size()));

    // Injecter le tag AVANT FinalEx
    EVP_CIPHER_CTX_ctrl(ctx, EVP_CTRL_GCM_SET_TAG,
                        16,
                        const_cast<uint8_t*>(msg.authTag.data()));

    int result = EVP_DecryptFinal_ex(ctx, plaintext.data() + len, &len);
    EVP_CIPHER_CTX_free(ctx);

    if (result <= 0)
        throw std::runtime_error("AESCipher: message corrompu ou falsifie !");

    return std::string(plaintext.begin(), plaintext.end());
}