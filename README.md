# PRCY Quantum Resistance - ML-DSA Integratie Gids

Dit repository bevat een praktisch stappenplan en voorbeeldcode om **ML-DSA** (CRYSTALS-Dilithium / FIPS 204) te integreren in een C++-project zoals PRCY via de **liboqs** bibliotheek.

> **Belangrijk**: Dit is een starter/gids, geen kant-en-klare volledige PRCY-fork. Volledige quantum-resistentie met behoud van RingCT en ring signatures is complex en vereist meer werk.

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

- `examples/ml_dsa_example.cpp` - Basis sign/verify voorbeeld
- `examples/CMakeLists.txt` - Hoe te linken tegen liboqs
- `docs/integration-notes.md` - Extra notities

## Licentie

Voorbeeldcode is MIT. liboqs heeft zijn eigen licentie (MIT).

## Disclaimer

Dit is educatief materiaal. Test grondig voordat je iets op mainnet zet.
