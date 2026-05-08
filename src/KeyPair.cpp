#include "KeyPair.h"
#include <openssl/ec.h>

KeyPair::KeyPair() : pkey_(nullptr) {
    // 1. Créer un contexte de génération de clés EC
    EVP_PKEY_CTX* ctx = EVP_PKEY_CTX_new_id(EVP_PKEY_EC, nullptr);
    if (!ctx)
        throw std::runtime_error("KeyPair: échec création contexte");

    // 2. Initialiser la génération
    if (EVP_PKEY_keygen_init(ctx) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        throw std::runtime_error("KeyPair: échec keygen_init");
    }

    // 3. Choisir la courbe P-256 (standard NIST, utilisé dans TLS 1.3)
    if (EVP_PKEY_CTX_set_ec_paramgen_curve_nid(ctx, NID_X9_62_prime256v1) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        throw std::runtime_error("KeyPair: échec sélection courbe P-256");
    }

    // 4. Générer la paire de clés
    if (EVP_PKEY_keygen(ctx, &pkey_) <= 0) {
        EVP_PKEY_CTX_free(ctx);
        throw std::runtime_error("KeyPair: échec génération clés");
    }

    EVP_PKEY_CTX_free(ctx);
}

std::vector<uint8_t> KeyPair::getPublicKeyBytes() const {
    // Obtenir la taille nécessaire
    size_t len = 0;
    if (EVP_PKEY_get_raw_public_key(pkey_, nullptr, &len) <= 0) {
        // Fallback : format non compressé via EC_KEY (65 bytes pour P-256)
        const EC_KEY* ecKey = EVP_PKEY_get0_EC_KEY(pkey_);
        const EC_POINT* point = EC_KEY_get0_public_key(ecKey);
        const EC_GROUP* group = EC_KEY_get0_group(ecKey);

        len = EC_POINT_point2oct(group, point,
                                 POINT_CONVERSION_UNCOMPRESSED,
                                 nullptr, 0, nullptr);
        std::vector<uint8_t> buf(len);
        EC_POINT_point2oct(group, point,
                           POINT_CONVERSION_UNCOMPRESSED,
                           buf.data(), len, nullptr);
        return buf;
    }

    std::vector<uint8_t> buf(len);
    EVP_PKEY_get_raw_public_key(pkey_, buf.data(), &len);
    return buf;
}

EVP_PKEY* KeyPair::publicKeyFromBytes(const std::vector<uint8_t>& bytes) {
    // Reconstruire la clé publique depuis les bytes (format non compressé)
    EC_GROUP* group = EC_GROUP_new_by_curve_name(NID_X9_62_prime256v1);
    EC_POINT* point = EC_POINT_new(group);

    EC_POINT_oct2point(group, point, bytes.data(), bytes.size(), nullptr);

    EC_KEY* ecKey = EC_KEY_new_by_curve_name(NID_X9_62_prime256v1);
    EC_KEY_set_public_key(ecKey, point);

    EVP_PKEY* pkey = EVP_PKEY_new();
    EVP_PKEY_assign_EC_KEY(pkey, ecKey);

    EC_POINT_free(point);
    EC_GROUP_free(group);

    return pkey;
}

EVP_PKEY* KeyPair::raw() const {
    return pkey_;
}

KeyPair::~KeyPair() {
    if (pkey_) EVP_PKEY_free(pkey_);
}