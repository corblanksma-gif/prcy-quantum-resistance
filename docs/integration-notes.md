# Integratie-notities voor PRCY-achtige codebases

## Opt-in aanpak (aanbevolen eerste stap)

1. Definieer een nieuw address type of script opcode voor ML-DSA.
2. Bij het creëren van een nieuw output kun je kiezen tussen klassieke en ML-DSA.
3. In de verification path: check welk type signature het is en roep de juiste verifier aan.
4. Bestaande UTXOs blijven onaangeroerd.

## Handige liboqs functies

- `OQS_SIG_new(OQS_SIG_alg_ml_dsa_65)`
- `OQS_SIG_keypair`
- `OQS_SIG_sign`
- `OQS_SIG_verify`

## Signature sizes (ongeveer)

| Scheme     | Public key | Signature |
|------------|------------|-----------|
| ECDSA      | 33 bytes   | ~72 bytes |
| ML-DSA-65  | ~1952 B    | ~3309 B   |
| SPHINCS+   | ~64 B      | ~8-17 KB  |

## Volgende stappen voor echte PRCY-integratie

- Pas wallet code aan (key generation, signing)
- Pas consensus / validation aan
- Overweeg hybrid signatures (ECDSA + ML-DSA) als extra veiligheid
- Test uitgebreid op testnet
- Documenteer migratiepad voor gebruikers

## Links

- liboqs: https://github.com/open-quantum-safe/liboqs
- NIST FIPS 204: https://csrc.nist.gov/pubs/fips/204/final
