# ML-DSA Integration Guide for PRCY-like Codebases

This document describes the practical steps to add post-quantum signatures (ML-DSA / CRYSTALS-Dilithium) to a C++ privacy-coin codebase (e.g. PRCY, which uses RingCT + ring signatures + secp256k1).

## Phase 1: Opt-in (Recommended Starting Point)

### 1.1 Add liboqs to the build system

```cmake
# In your top-level CMakeLists.txt or depends
find_package(liboqs REQUIRED)
target_link_libraries(your_target PRIVATE OQS::oqs)
```

Or vendor liboqs as a subdirectory.

### 1.2 Define a new output / address type

```cpp
enum class OutputType : uint8_t {
    Classical = 0,   // existing ECDSA / RingCT
    MlDsa      = 1,   // pure ML-DSA
    Hybrid     = 2    // ECDSA + ML-DSA (Phase 2)
};
```

### 1.3 Extend verification

See `examples/verification_sketch.cpp` for a concrete sketch.

### 1.4 Wallet changes

- Add key generation for ML-DSA alongside existing keys.
- When creating a new output, allow the user (or config) to choose the type.
- Existing UTXOs remain untouched.

### 1.5 Testing

- Deploy on testnet.
- Create new ML-DSA addresses.
- Send and receive transactions.
- Verify that classical UTXOs still work.

## Phase 2: Hybrid Signatures

Require both an ECDSA signature and an ML-DSA signature for new outputs. This provides a safer migration path.

## Phase 3: Full Migration

Adapting RingCT and ring signatures to be quantum-resistant is significantly more complex. Options include:

- Research into post-quantum ring signatures.
- Alternative privacy techniques.
- Gradual sunset of classical outputs.

## Signature Size Impact

| Scheme     | Public key | Signature  |
|------------|------------|------------|
| ECDSA      | 33 B       | ~72 B      |
| ML-DSA-65  | 1952 B     | 3309 B     |

Larger signatures affect block size and fees. Consider this when setting block limits or fee policies.

## References

- liboqs: https://github.com/open-quantum-safe/liboqs
- NIST FIPS 204: https://csrc.nist.gov/pubs/fips/204/final
