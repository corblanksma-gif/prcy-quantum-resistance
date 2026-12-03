# Full ML-DSA Integration Elaboration

This document expands the integration steps with concrete code sketches for a PRCY-like C++ codebase.

## 1. Key Generation (Wallet)

```cpp
#include <oqs/oqs.h>
#include <vector>

struct MlDsaKeypair {
    std::vector<uint8_t> public_key;
    std::vector<uint8_t> secret_key;
};

MlDsaKeypair GenerateMlDsaKeypair() {
    OQS_init();
    OQS_SIG *sig = OQS_SIG_new(OQS_SIG_alg_ml_dsa_65);
    MlDsaKeypair kp;
    kp.public_key.resize(sig->length_public_key);
    kp.secret_key.resize(sig->length_secret_key);
    OQS_SIG_keypair(sig, kp.public_key.data(), kp.secret_key.data());
    OQS_SIG_free(sig);
    return kp;
}
```

## 2. Signing

```cpp
std::vector<uint8_t> SignMlDsa(const MlDsaKeypair& kp,
                               const uint8_t* msg, size_t msg_len) {
    OQS_SIG *sig = OQS_SIG_new(OQS_SIG_alg_ml_dsa_65);
    std::vector<uint8_t> signature(sig->length_signature);
    size_t sig_len;
    OQS_SIG_sign(sig, signature.data(), &sig_len, msg, msg_len, kp.secret_key.data());
    signature.resize(sig_len);
    OQS_SIG_free(sig);
    return signature;
}
```

## 3. Output Serialization Sketch

```cpp
// Simple length-prefixed format for an ML-DSA output
// [type:1][pubkey_len:2][pubkey][amount:8] ...

void SerializeMlDsaOutput(const Output& out, std::vector<uint8_t>& outbuf) {
    outbuf.push_back(static_cast<uint8_t>(out.type));
    uint16_t pk_len = static_cast<uint16_t>(out.mldsa_pubkey.size());
    outbuf.push_back(pk_len & 0xff);
    outbuf.push_back((pk_len >> 8) & 0xff);
    outbuf.insert(outbuf.end(), out.mldsa_pubkey.begin(), out.mldsa_pubkey.end());
    // ... amount, etc.
}
```

## 4. Verification Path (expanded)

See `examples/verification_sketch.cpp` for the switch-based verifier.

In a real system the signature blob for hybrid outputs should be length-prefixed:

```
[ecdsa_sig_len:1 or 2][ecdsa_sig][mldsa_sig_len:2][mldsa_sig]
```

## 5. Wallet Address Generation

- Derive a new address type (e.g. prefix `pq1` or a new version byte).
- Store both classical and ML-DSA keys if hybrid is desired.
- For pure ML-DSA addresses only the ML-DSA public key is needed.

## 6. Consensus Rules

- Accept both classical and ML-DSA outputs during the transition.
- Optionally require hybrid for newly created outputs after a certain height.
- Reject invalid signatures of either type.

## 7. Migration Path for Users

1. Users create new ML-DSA (or hybrid) addresses.
2. They move funds from old addresses to new ones.
3. After a sunset height, classical outputs can be disabled for new creations.

## 8. Testing Checklist

- [ ] Key generation produces valid keys
- [ ] Sign + verify round-trip succeeds
- [ ] Classical outputs still verify
- [ ] ML-DSA outputs verify
- [ ] Hybrid outputs require both signatures
- [ ] Serialization / deserialization round-trip
- [ ] Testnet transactions with mixed types
- [ ] Block size impact measurement

## 9. Build Integration Tips

```bash
# Minimal liboqs build for faster compilation
cmake -DOQS_MINIMAL_BUILD="SIG_ml_dsa_65" ..
```

Link order matters: put object files before `-loqs`.

## 10. Known Limitations

- Ring signatures and RingCT are not addressed here. Full quantum-resistant privacy requires additional research.
- Signature size is significantly larger.
- This is an opt-in design; existing funds remain safe.
