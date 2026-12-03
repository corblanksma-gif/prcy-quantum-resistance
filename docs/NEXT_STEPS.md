# Next Steps

## Immediate (Phase 1 – Opt-in)

1. Integrate liboqs into the project build system.
2. Add a new output/address type for ML-DSA.
3. Extend the signature verification path (see `examples/verification_sketch.cpp`).
4. Update the wallet for ML-DSA key generation and signing.
5. Test thoroughly on a testnet.

## Medium term (Phase 2 – Hybrid)

- Implement dual-signature outputs (ECDSA + ML-DSA).
- Provide a migration path for users.

## Long term (Phase 3)

- Research or implement post-quantum privacy techniques (ring signatures, etc.).
- Plan a sunset for classical outputs.

## Practical Considerations

- Signature size increase (~50×).
- Block size / fee impact.
- Privacy set size if adoption is partial.
- Thorough testing and documentation for users.

All example code in this repository has been successfully compiled and executed against liboqs.
