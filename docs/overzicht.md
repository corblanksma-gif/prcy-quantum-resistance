# Overzicht

## Belangrijkste bestanden

| Bestand | Doel |
|---------|------|
| `examples/ml_dsa_example.cpp` | Basis ML-DSA keygen + sign + verify |
| `examples/hybrid_liboqs_only.cpp` | Hybrid demo (twee ML-DSA signatures) |
| `examples/hybrid_signature_example.cpp` | Hybrid met ECDSA (vereist OpenSSL) |
| `run_examples.sh` | Bouw en run alle voorbeelden |
| `docs/prcy-integration-sketch.md` | Schets voor integratie in een privacy-coin |
| `docs/next-steps.md` | Fases (opt-in → hybrid → volledig) |
| `docs/successful-run.md` | Bevestigde output van de tests |

## Snel starten

```bash
git clone https://github.com/corblanksma-gif/prcy-quantum-resistance.git
cd prcy-quantum-resistance
chmod +x run_examples.sh
./run_examples.sh
```

## Volgende stappen voor echte integratie

1. liboqs in de build system van het project hangen
2. Nieuw address/output type toevoegen
3. Verification path uitbreiden
4. Wallet keygen + signing aanpassen
5. Testen op testnet

Zie `docs/prcy-integration-sketch.md` voor meer detail.
