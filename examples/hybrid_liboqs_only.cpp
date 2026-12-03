#include <oqs/oqs.h>
#include <iostream>
#include <vector>
#include <cstring>

// Pure liboqs hybrid demo (twee ML-DSA signatures).
// Handig als OpenSSL niet beschikbaar is, of als demonstratie van dual-signature.

int main() {
    OQS_init();

    const char *sig_name = OQS_SIG_alg_ml_dsa_65;
    if (!OQS_SIG_alg_is_enabled(sig_name)) {
        std::cerr << "ML-DSA-65 not enabled\n";
        return 1;
    }

    OQS_SIG *sig1 = OQS_SIG_new(sig_name);
    OQS_SIG *sig2 = OQS_SIG_new(sig_name);
    if (!sig1 || !sig2) return 1;

    std::vector<uint8_t> pk1(sig1->length_public_key), sk1(sig1->length_secret_key);
    std::vector<uint8_t> pk2(sig2->length_public_key), sk2(sig2->length_secret_key);

    if (OQS_SIG_keypair(sig1, pk1.data(), sk1.data()) != OQS_SUCCESS ||
        OQS_SIG_keypair(sig2, pk2.data(), sk2.data()) != OQS_SUCCESS) {
        std::cerr << "Keygen failed\n";
        return 1;
    }

    const char *msg = "Hybrid demo (two ML-DSA signatures)";
    size_t msg_len = strlen(msg);

    std::vector<uint8_t> sigbuf1(sig1->length_signature), sigbuf2(sig2->length_signature);
    size_t len1, len2;

    if (OQS_SIG_sign(sig1, sigbuf1.data(), &len1, (const uint8_t*)msg, msg_len, sk1.data()) != OQS_SUCCESS ||
        OQS_SIG_sign(sig2, sigbuf2.data(), &len2, (const uint8_t*)msg, msg_len, sk2.data()) != OQS_SUCCESS) {
        std::cerr << "Sign failed\n";
        return 1;
    }

    bool ok1 = OQS_SIG_verify(sig1, (const uint8_t*)msg, msg_len, sigbuf1.data(), len1, pk1.data()) == OQS_SUCCESS;
    bool ok2 = OQS_SIG_verify(sig2, (const uint8_t*)msg, msg_len, sigbuf2.data(), len2, pk2.data()) == OQS_SUCCESS;

    std::cout << "Hybrid (dual ML-DSA) result:\n";
    std::cout << "  Signature 1: " << (ok1 ? "OK" : "FAIL") << " (" << len1 << " bytes)\n";
    std::cout << "  Signature 2: " << (ok2 ? "OK" : "FAIL") << " (" << len2 << " bytes)\n";
    std::cout << "  Combined: " << (ok1 && ok2 ? "SUCCESS" : "FAILED") << "\n";

    OQS_SIG_free(sig1);
    OQS_SIG_free(sig2);
    OQS_destroy();
    return 0;
}
