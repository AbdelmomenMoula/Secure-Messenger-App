#include "EncryptedMessage.h"

std::vector<uint8_t> EncryptedMessage::serialize() const {
    // Format : [4 bytes taille][iv 12B][ciphertext][authTag 16B]
    uint32_t cipherSize = static_cast<uint32_t>(ciphertext.size());

    std::vector<uint8_t> buffer;
    buffer.reserve(4 + 12 + cipherSize + 16);

    // 1. Taille du ciphertext sur 4 bytes (big-endian)
    buffer.push_back((cipherSize >> 24) & 0xFF);
    buffer.push_back((cipherSize >> 16) & 0xFF);
    buffer.push_back((cipherSize >>  8) & 0xFF);
    buffer.push_back((cipherSize      ) & 0xFF);

    // 2. IV (12 bytes)
    buffer.insert(buffer.end(), iv.begin(), iv.end());

    // 3. Ciphertext
    buffer.insert(buffer.end(), ciphertext.begin(), ciphertext.end());

    // 4. AuthTag (16 bytes)
    buffer.insert(buffer.end(), authTag.begin(), authTag.end());

    return buffer;
}

EncryptedMessage EncryptedMessage::deserialize(const std::vector<uint8_t>& data) {
    // Taille minimale : 4 + 12 + 0 + 16 = 32 bytes
    if (data.size() < 32) {
        throw std::runtime_error("Buffer trop court pour désérialiser");
    }

    EncryptedMessage msg;

    // 1. Lire la taille du ciphertext
    uint32_t cipherSize = (data[0] << 24) | (data[1] << 16)
                        | (data[2] <<  8) |  data[3];

    if (data.size() < 4 + 12 + cipherSize + 16) {
        throw std::runtime_error("Buffer incomplet");
    }

    // 2. Extraire IV
    msg.iv.assign(data.begin() + 4, data.begin() + 4 + 12);

    // 3. Extraire ciphertext
    msg.ciphertext.assign(data.begin() + 16, data.begin() + 16 + cipherSize);

    // 4. Extraire authTag
    msg.authTag.assign(data.begin() + 16 + cipherSize,
                       data.begin() + 16 + cipherSize + 16);

    return msg;
}