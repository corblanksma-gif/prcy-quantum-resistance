# PRCY Quantum Resistance - ML-DSA Integratie Gids

Dit repository bevat een praktisch stappenplan en voorbeeldcode om **ML-DSA** (CRYSTALS-Dilithium / FIPS 204) te integreren in een C++-project zoals PRCY via de **liboqs** bibliotheek.

> **Belangrijk**: Dit is een starter/gids, geen kant-en-klare volledige PRCY-fork. Volledige quantum-resistentie met behoud van RingCT en ring signatures is complex en vereist meer werk.

## Snel starten

```bash
# 1. liboqs installeren (zie hieronder)
# 2. Voorbeelden bouwen
chmod +x build_examples.sh
./build_examples.sh

# 3. Runnen
./build/ml_dsa_example
./build/hybrid_example
```

## Waarom ML-DSA?

- NIST-gestandaardiseerd (FIPS 204)
- Goede C/C++-ondersteuning via liboqs
- Relatief makkelijk opt-in te maken
- Gebruikt door o.a. Algorand en Quantus

## Stappenplan

### 1. liboqs installeren / bouwen

```bash
git clone https://github.com/open-quantum-safe/liboqs.git
cd liboqs
mkdir build && cd build
cmake -GNinja -DCMAKE_BUILD_TYPE=Release -DBUILD_SHARED_LIBS=ON ..
ninja
sudo ninja install
```

### 2. Basisintegratie in C++

Zie de voorbeelden in de map `examples/`.

### 3. Opt-in in PRCY-achtige codebase

- Voeg een nieuwe address/script type toe
- Gebruik ML-DSA alleen voor nieuwe outputs (bestaande blijven werken)
- Pas signature verification aan in de consensus-code
- Test eerst op testnet

### 4. Belangrijke aandachtspunten voor privacy coins

- Signature size is groter (~3-4 KB i.p.v. ~64 bytes)
- Ring signatures + RingCT aanpassen is niet triviaal
- Overweeg eerst alleen opt-in voor nieuwe adressen

## Bestanden

| Bestand | Beschrijving |
|---------|--------------|
| `examples/ml_dsa_example.cpp` | Basis ML-DSA sign/verify |
| `examples/hybrid_signature_example.cpp` | Hybride ECDSA + ML-DSA |
| `examples/CMakeLists.txt` | Build configuratie |
| `build_examples.sh` | Simpel build script |
| `docs/integration-notes.md` | Extra notities |
| `docs/prcy-integration-sketch.md` | Integratieschets |
| `docs/next-steps.md` | Volgende stappen |

## Licentie

Voorbeeldcode is MIT. liboqs heeft zijn eigen licentie (MIT).

## Disclaimer

Dit is educatief materiaal. Test grondig voordat je iets op mainnet zet.
