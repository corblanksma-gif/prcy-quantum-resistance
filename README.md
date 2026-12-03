# PRCY Quantum Resistance – ML-DSA Integration Guide

Practical starter repository for adding post-quantum signatures (ML-DSA / FIPS 204) to a C++ privacy-coin codebase such as PRCY via liboqs.

**This is a guide and set of working examples, not a full PRCY fork.**

## Quick Start

```bash
git clone https://github.com/corblanksma-gif/prcy-quantum-resistance.git
cd prcy-quantum-resistance

# Install liboqs (minimal build recommended)
git clone https://github.com/open-quantum-safe/liboqs.git
cd liboqs && mkdir build && cd build
cmake -GNinja -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON -DOQS_MINIMAL_BUILD="SIG_ml_dsa_65" ..
ninja && sudo ninja install
cd ../..

# Build and run examples
chmod +x run_examples.sh
./run_examples.sh
```

## Confirmed Working Output

**ML-DSA example:**
```
Keypair generated successfully
Public key length: 1952 bytes
Secret key length: 4032 bytes
Signature created (3309 bytes)
Signature verified successfully!
```

**Hybrid (dual ML-DSA):**
```
Hybrid (dual ML-DSA) result:
  Signature 1: OK (3309 bytes)
  Signature 2: OK (3309 bytes)
  Combined: SUCCESS
```

## Documentation

| File | Description |
|------|-------------|
| `docs/FULL_INTEGRATION.md` | Complete elaboration of all integration steps |
| `docs/INTEGRATION_GUIDE.md` | Phase-by-phase guide |
| `docs/NEXT_STEPS.md` | Immediate next steps |
| `docs/prcy-integration-sketch.md` | Address types and verification ideas |
| `examples/verification_sketch.cpp` | Verification path sketch |
| `examples/wallet_sketch.cpp` | Wallet keygen + signing sketch |

## License

MIT (see LICENSE). liboqs is also MIT.

## Disclaimer

Educational material. Test thoroughly before any mainnet use. Full RingCT + ring-signature quantum resistance is a separate research problem.
