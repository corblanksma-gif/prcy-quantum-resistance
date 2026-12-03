# Concretere integratieschets voor PRCY-achtige codebase

## 1. Nieuwe address / script type

Voeg een nieuw output type toe, bijvoorbeeld:

```cpp
// In script of output struct
enum OutputType {
    OUTPUT_CLASSICAL = 0,   // huidige ECDSA / RingCT
    OUTPUT_ML_DSA    = 1,   // pure ML-DSA
    OUTPUT_HYBRID    = 2    // ECDSA + ML-DSA
};
```

## 2. Verification path aanpassen

In de consensus validation (bijv. CheckTransaction of VerifyScript):

```cpp
bool VerifySignature(const Output& out, const uint8_t* msg, size_t msg_len,
                     const uint8_t* sig, size_t sig_len) {
    switch (out.type) {
        case OUTPUT_CLASSICAL:
            return VerifyECDSA(out.pubkey, msg, msg_len, sig, sig_len);
        case OUTPUT_ML_DSA:
            return VerifyMLDSA(out.pq_pubkey, msg, msg_len, sig, sig_len);
        case OUTPUT_HYBRID:
            return VerifyECDSA(...) && VerifyMLDSA(...);
        default:
            return false;
    }
}
```

## 3. Wallet aanpassingen

- Bij key generation: optie om ML-DSA keypair te maken naast klassieke key
- Bij signing: afhankelijk van output type de juiste signature(s) maken
- Bestaande UTXOs blijven onaangeroerd

## 4. Praktische tips

- Begin met **opt-in** voor nieuwe adressen
- Test eerst op testnet
- Houd rekening met grotere signatures (block size / fees)
- Overweeg hybrid als overgangsfase

## 5. Volgende concrete stappen

1. liboqs in de build system van PRCY hangen (CMake / depends)
2. Nieuwe output type toevoegen
3. Verification functie uitbreiden
4. Wallet keygen + signing aanpassen
5. Unit tests schrijven
6. Testnet hardfork / softfork plannen
