#include <oqs/oqs.h>
#include <vector>
#include <iostream>

// Minimal wallet-side sketch for ML-DSA key generation and signing.

struct MlDsaKeypair {
    std::vector<uint8_t> public_key;
    std::vector<uint8_t> secret_key;
};

MlDsaKeypair GenerateMlDsaKeypair() {
    OQS_init();
    OQS_SIG *sig = OQS_SIG_new(OQS_SIG_alg_ml_dsa_65);
    if (!sig) throw std::runtime_error("Failed to create SIG object");

    MlDsaKeypair kp;
    kp.public_key.resize(sig->length_public_key);
    kp.secret_key.resize(sig->length_secret_key);

    if (OQS_SIG_keypair(sig, kp.public_key.data(), kp.secret_key.data()) != OQS_SUCCESS) {
        OQS_SIG_free(sig);
        throw std::runtime_error("Keypair generation failed");
    }
    OQS_SIG_free(sig);
    return kp;
}

std::vector<uint8_t> SignMessage(const MlDsaKeypair& kp,
                                 const uint8_t* msg, size_t msg_len) {
    OQS_SIG *sig = OQS_SIG_new(OQS_SIG_alg_ml_dsa_65);
    std::vector<uint8_t> signature(sig->length_signature);
    size_t sig_len = 0;

    if (OQS_SIG_sign(sig, signature.data(), &sig_len,
                     msg, msg_len, kp.secret_key.data()) != OQS_SUCCESS) {
        OQS_SIG_free(sig);
        throw std::runtime_error("Signing failed");
    }
    signature.resize(sig_len);
    OQS_SIG_free(sig);
    return signature;
}

int main() {
    try {
        auto kp = GenerateMlDsaKeypair();
        std::cout << "Generated ML-DSA keypair\n";
        std::cout << "Public key size: " << kp.public_key.size() << " bytes\n";

        const char* message = "wallet signing demo";
        auto signature = SignMessage(kp,
            reinterpret_cast<const uint8_t*>(message), strlen(message));

        std::cout << "Signature size: " << signature.size() << " bytes\n";
        std::cout << "Wallet sketch completed successfully\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
