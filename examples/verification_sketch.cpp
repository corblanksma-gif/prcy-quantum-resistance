#include <oqs/oqs.h>
#include <cstdint>
#include <vector>
#include <cstring>

// Sketch of a verification function for a mixed classical / ML-DSA system.
// In a real codebase this would live in the consensus validation path.

enum class OutputType : uint8_t {
    Classical = 0,
    MlDsa     = 1,
    Hybrid    = 2
};

struct Output {
    OutputType type;
    std::vector<uint8_t> classical_pubkey;   // 33 bytes for compressed secp256k1
    std::vector<uint8_t> mldsa_pubkey;       // ~1952 bytes
};

// Placeholder for existing ECDSA verification
bool VerifyECDSA(const uint8_t* pubkey, const uint8_t* msg, size_t msg_len,
                 const uint8_t* sig, size_t sig_len) {
    // Call existing secp256k1 verification here
    return true; // stub
}

bool VerifyMLDSA(const uint8_t* pubkey, size_t pubkey_len,
                 const uint8_t* msg, size_t msg_len,
                 const uint8_t* sig, size_t sig_len) {
    OQS_SIG *sig_obj = OQS_SIG_new(OQS_SIG_alg_ml_dsa_65);
    if (!sig_obj) return false;

    OQS_STATUS status = OQS_SIG_verify(sig_obj, msg, msg_len, sig, sig_len, pubkey);
    OQS_SIG_free(sig_obj);
    return status == OQS_SUCCESS;
}

bool VerifyOutput(const Output& out,
                  const uint8_t* msg, size_t msg_len,
                  const uint8_t* sig, size_t sig_len) {
    switch (out.type) {
        case OutputType::Classical:
            return VerifyECDSA(out.classical_pubkey.data(), msg, msg_len, sig, sig_len);

        case OutputType::MlDsa:
            return VerifyMLDSA(out.mldsa_pubkey.data(), out.mldsa_pubkey.size(),
                               msg, msg_len, sig, sig_len);

        case OutputType::Hybrid: {
            // In a real hybrid the signature buffer would contain both signatures
            // (e.g. length-prefixed). This is a simplified sketch.
            bool ecdsa_ok = VerifyECDSA(out.classical_pubkey.data(), msg, msg_len, sig, sig_len);
            bool mldsa_ok = VerifyMLDSA(out.mldsa_pubkey.data(), out.mldsa_pubkey.size(),
                                        msg, msg_len, sig, sig_len);
            return ecdsa_ok && mldsa_ok;
        }

        default:
            return false;
    }
}
