#include <oqs/oqs.h>
#include <iostream>
#include <vector>
#include <cstring>
#include <openssl/ecdsa.h>
#include <openssl/obj_mac.h>
#include <openssl/bn.h>

// Simpel hybride voorbeeld: ECDSA + ML-DSA
// In de praktijk zou je dit netjes verpakken in een struct/class

int main() {
    OQS_init();

    const char *sig_name = OQS_SIG_alg_ml_dsa_65;
    if (!OQS_SIG_alg_is_enabled(sig_name)) {
        std::cerr << "ML-DSA not enabled\n";
        return 1;
    }

    OQS_SIG *pq_sig = OQS_SIG_new(sig_name);
    if (!pq_sig) return 1;

    // PQ keypair
    std::vector<uint8_t> pq_pk(pq_sig->length_public_key);
    std::vector<uint8_t> pq_sk(pq_sig->length_secret_key);
    if (OQS_SIG_keypair(pq_sig, pq_pk.data(), pq_sk.data()) != OQS_SUCCESS) {
        std::cerr << "PQ keygen failed\n";
        return 1;
    }

    // Klassieke ECDSA key (secp256k1) via OpenSSL
    EC_KEY *ec_key = EC_KEY_new_by_curve_name(NID_secp256k1);
    if (!ec_key || EC_KEY_generate_key(ec_key) != 1) {
        std::cerr << "ECDSA keygen failed\n";
        return 1;
    }

    const char *msg = "Hybrid signature demo for PRCY";
    size_t msg_len = strlen(msg);

    // PQ signature
    std::vector<uint8_t> pq_sig_buf(pq_sig->length_signature);
    size_t pq_sig_len;
    if (OQS_SIG_sign(pq_sig, pq_sig_buf.data(), &pq_sig_len,
                     (const uint8_t*)msg, msg_len, pq_sk.data()) != OQS_SUCCESS) {
        std::cerr << "PQ sign failed\n";
        return 1;
    }

    // ECDSA signature (simpel)
    unsigned int ecdsa_sig_len = ECDSA_size(ec_key);
    std::vector<unsigned char> ecdsa_sig(ecdsa_sig_len);
    if (ECDSA_sign(0, (const unsigned char*)msg, msg_len,
                   ecdsa_sig.data(), &ecdsa_sig_len, ec_key) != 1) {
        std::cerr << "ECDSA sign failed\n";
        return 1;
    }

    std::cout << "Hybrid signature created\n";
    std::cout << "PQ sig length: " << pq_sig_len << " bytes\n";
    std::cout << "ECDSA sig length: " << ecdsa_sig_len << " bytes\n";

    // Verificatie (beide moeten slagen)
    bool pq_ok = (OQS_SIG_verify(pq_sig, (const uint8_t*)msg, msg_len,
                                 pq_sig_buf.data(), pq_sig_len, pq_pk.data()) == OQS_SUCCESS);

    bool ecdsa_ok = (ECDSA_verify(0, (const unsigned char*)msg, msg_len,
                                  ecdsa_sig.data(), ecdsa_sig_len, ec_key) == 1);

    std::cout << "PQ verify: " << (pq_ok ? "OK" : "FAIL") << "\n";
    std::cout << "ECDSA verify: " << (ecdsa_ok ? "OK" : "FAIL") << "\n";
    std::cout << "Hybrid result: " << (pq_ok && ecdsa_ok ? "SUCCESS" : "FAILED") << "\n";

    OQS_SIG_free(pq_sig);
    EC_KEY_free(ec_key);
    OQS_destroy();

    return 0;
}
