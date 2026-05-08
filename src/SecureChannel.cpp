#include "SecureChannel.h"
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <sstream>

static std::string toHex(const std::vector<uint8_t>& data, size_t maxBytes = 16) {
    std::ostringstream oss;
    for (size_t i = 0; i < std::min<size_t>(data.size(), maxBytes); ++i)
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)data[i];
    if (data.size() > maxBytes) oss << "...";
    return oss.str();
}

SecureChannel::SecureChannel(Server& server)
    : server_(server), socket_(-1), isListener_(false) {}

void SecureChannel::handshake(int sock, bool isListener) {
    socket_     = sock;
    isListener_ = isListener;

    std::cout << "\n+--------------------------------------+" << std::endl;
    std::cout << "|      HANDSHAKE ECDH (P-256)          |" << std::endl;
    std::cout << "+--------------------------------------+" << std::endl;

    auto pubKey = localKeys_.getPublicKeyBytes();
    std::cout << "\n[1/4] Generation paire de cles EC P-256" << std::endl;
    std::cout << "      Cle publique locale  : " << toHex(pubKey) << "..." << std::endl;

    std::vector<uint8_t> remotePubBytes;

    if (isListener_) {
        std::cout << "\n[2/4] Reception cle publique distante..." << std::endl;
        remotePubBytes = server_.receiveBytes(socket_);
        std::cout << "      Cle publique recue   : " << toHex(remotePubBytes) << "..." << std::endl;
        std::cout << "\n[2/4] Envoi cle publique locale..." << std::endl;
        server_.sendBytes(socket_, pubKey);
        std::cout << "      Cle publique envoyee : " << toHex(pubKey) << "..." << std::endl;
    } else {
        std::cout << "\n[2/4] Envoi cle publique locale..." << std::endl;
        server_.sendBytes(socket_, pubKey);
        std::cout << "      Cle publique envoyee : " << toHex(pubKey) << "..." << std::endl;
        std::cout << "\n[2/4] Reception cle publique distante..." << std::endl;
        remotePubBytes = server_.receiveBytes(socket_);
        std::cout << "      Cle publique recue   : " << toHex(remotePubBytes) << "..." << std::endl;
    }

    if (remotePubBytes.empty())
        throw std::runtime_error("Handshake: cle publique distante vide !");

    std::cout << "\n[3/4] Calcul du secret partage ECDH..." << std::endl;
    EVP_PKEY* remotePub = KeyPair::publicKeyFromBytes(remotePubBytes);
    auto sharedSecret   = CryptoEngine::computeSharedSecret(localKeys_.raw(), remotePub);
    std::cout << "      Secret partage (S)   : " << toHex(sharedSecret) << "..." << std::endl;
    std::cout << "      Taille               : " << sharedSecret.size() << " bytes" << std::endl;

    std::cout << "\n[4/4] Derivation cle AES-256 via HKDF-SHA256..." << std::endl;
    auto aesKey = CryptoEngine::deriveAESKey(sharedSecret);
    std::cout << "      Cle AES-256          : " << toHex(aesKey) << "..." << std::endl;
    std::cout << "      Taille               : " << aesKey.size() << " bytes" << std::endl;

    cipher_ = std::make_unique<AESCipher>(std::move(aesKey));

    std::fill(sharedSecret.begin(), sharedSecret.end(), 0);
    EVP_PKEY_free(remotePub);

    std::cout << "\n[OK] Canal securise etabli !" << std::endl;
    std::cout << "+--------------------------------------+\n" << std::endl;
}

void SecureChannel::sendMessage(const std::string& plaintext) {
    std::cout << "\n+--- ENVOI -----------------------------------" << std::endl;
    std::cout << "| [1/3] Plaintext    : \"" << plaintext << "\"" << std::endl;
    std::cout << "|       Taille       : " << plaintext.size() << " bytes" << std::endl;

    auto encrypted = cipher_->encrypt(plaintext);

    std::cout << "| [2/3] Chiffrement AES-256-GCM" << std::endl;
    std::cout << "|       IV (96 bits) : " << toHex(encrypted.iv) << std::endl;
    std::cout << "|       Ciphertext   : " << toHex(encrypted.ciphertext) << "..." << std::endl;
    std::cout << "|       Auth Tag     : " << toHex(encrypted.authTag) << std::endl;

    auto serialized = encrypted.serialize();
    std::cout << "| [3/3] Serialisation + envoi sur socket" << std::endl;
    std::cout << "|       Taille totale: " << serialized.size() << " bytes" << std::endl;
    std::cout << "+--------------------------------------------\n" << std::endl;

    server_.sendBytes(socket_, serialized);
}

std::string SecureChannel::receiveMessage() {
    auto data = server_.receiveBytes(socket_);

    std::cout << "\n+--- RECEPTION -------------------------------" << std::endl;
    std::cout << "| [1/3] Donnees recues  : " << data.size() << " bytes" << std::endl;

    auto msg = EncryptedMessage::deserialize(data);

    std::cout << "| [2/3] Deserialisation" << std::endl;
    std::cout << "|       IV (96 bits) : " << toHex(msg.iv) << std::endl;
    std::cout << "|       Ciphertext   : " << toHex(msg.ciphertext) << "..." << std::endl;
    std::cout << "|       Auth Tag     : " << toHex(msg.authTag) << std::endl;

    std::cout << "| [3/3] Dechiffrement AES-256-GCM + verif. Auth Tag..." << std::endl;
    std::string result = cipher_->decrypt(msg);
    std::cout << "|       Plaintext    : \"" << result << "\"" << std::endl;
    std::cout << "|       [OK] Integrite verifiee" << std::endl;
    std::cout << "+--------------------------------------------\n" << std::endl;

    return result;
}