#include <oqs/oqs.h>
#include <iostream>
#include <vector>
#include <cstring>

int main() {
    OQS_STATUS status;

    // Initialiseer liboqs
    OQS_init();

    // Kies ML-DSA-65 (aanbevolen balans)
    const char *sig_name = OQS_SIG_alg_ml_dsa_65;
    if (!OQS_SIG_alg_is_enabled(sig_name)) {
        std::cerr << "ML-DSA-65 is not enabled in this build of liboqs\n";
        return 1;
    }

    OQS_SIG *sig = OQS_SIG_new(sig_name);
    if (sig == nullptr) {
        std::cerr << "Failed to create signature object\n";
        return 1;
    }

    // Genereer keypair
    std::vector<uint8_t> public_key(sig->length_public_key);
    std::vector<uint8_t> secret_key(sig->length_secret_key);

    status = OQS_SIG_keypair(sig, public_key.data(), secret_key.data());
    if (status != OQS_SUCCESS) {
        std::cerr << "Keypair generation failed\n";
        OQS_SIG_free(sig);
        return 1;
    }

    std::cout << "Keypair generated successfully\n";
    std::cout << "Public key length: " << sig->length_public_key << " bytes\n";
    std::cout << "Secret key length: " << sig->length_secret_key << " bytes\n";

    // Bericht om te tekenen
    const char *message = "Hello from PRCY quantum resistance demo";
    size_t message_len = strlen(message);

    // Signature
    std::vector<uint8_t> signature(sig->length_signature);
    size_t signature_len;

    status = OQS_SIG_sign(sig, signature.data(), &signature_len,
                          reinterpret_cast<const uint8_t*>(message), message_len,
                          secret_key.data());
    if (status != OQS_SUCCESS) {
        std::cerr << "Signing failed\n";
        OQS_SIG_free(sig);
        return 1;
    }

    std::cout << "Signature created (" << signature_len << " bytes)\n";

    // Verifieer
    status = OQS_SIG_verify(sig, reinterpret_cast<const uint8_t*>(message), message_len,
                            signature.data(), signature_len, public_key.data());
    if (status == OQS_SUCCESS) {
        std::cout << "Signature verified successfully!\n";
    } else {
        std::cout << "Signature verification failed\n";
    }

    OQS_SIG_free(sig);
    OQS_destroy();

    return 0;
}
