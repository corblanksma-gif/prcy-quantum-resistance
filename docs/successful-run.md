# Succesvolle run (sandbox)

De voorbeelden zijn succesvol gebouwd en gedraaid met liboqs (minimal build, alleen ML-DSA-65).

## ML-DSA example

```
Keypair generated successfully
Public key length: 1952 bytes
Secret key length: 4032 bytes
Signature created (3309 bytes)
Signature verified successfully!
```

## Hybrid (dual ML-DSA)

```
Hybrid (dual ML-DSA) result:
  Signature 1: OK (3309 bytes)
  Signature 2: OK (3309 bytes)
  Combined: SUCCESS
```

## Tips

- Gebruik `OQS_MINIMAL_BUILD="SIG_ml_dsa_65"` voor een snelle build.
- Linkvolgorde: object files eerst, daarna `-loqs`.
- Voor echte hybrid met ECDSA is OpenSSL nodig (`libssl-dev`).
- De pure-liboqs hybrid (`hybrid_liboqs_only.cpp`) werkt overal waar liboqs beschikbaar is.
