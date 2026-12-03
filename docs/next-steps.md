# Volgende stappen

## Wat je nu kunt doen

1. **liboqs installeren** (zie README)
2. **Voorbeelden bouwen**:
   ```bash
   chmod +x build_examples.sh
   ./build_examples.sh
   ```
3. **Code bestuderen** in `examples/`

## Richting echte PRCY-integratie

### Fase 1: Opt-in (makkelijkst)
- Nieuwe address type voor ML-DSA
- Alleen nieuwe outputs gebruiken PQ
- Bestaande UTXOs blijven werken

### Fase 2: Hybrid (aanbevolen overgang)
- Zowel ECDSA als ML-DSA vereisen
- Extra veiligheid tijdens migratie

### Fase 3: Volledige migratie
- Ring signatures + RingCT aanpassen (complex)
- Of overstappen naar andere privacy techniek

## Belangrijke aandachtspunten

| Aspect              | Impact                          |
|---------------------|---------------------------------|
| Signature size      | ~3-4 KB i.p.v. ~70 bytes       |
| Block size          | Groter → fees of block limit    |
| RingCT              | Moet aangepast worden          |
| Privacy set         | Mogelijk kleiner bij opt-in    |
| Testen              | Grondig op testnet eerst       |

## Handige links

- [liboqs](https://github.com/open-quantum-safe/liboqs)
- [NIST FIPS 204 (ML-DSA)](https://csrc.nist.gov/pubs/fips/204/final)
- [Open Quantum Safe](https://openquantumsafe.org/)
