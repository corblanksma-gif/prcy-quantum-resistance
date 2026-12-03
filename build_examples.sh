#!/bin/bash
# Simpel build script voor de voorbeelden

set -e

echo "=== Building PRCY Quantum Resistance examples ==="

# Check of liboqs is geïnstalleerd
if ! pkg-config --exists liboqs; then
    echo "Error: liboqs niet gevonden. Installeer eerst liboqs."
    echo "Zie README.md voor instructies."
    exit 1
fi

mkdir -p build
cd build

cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

echo ""
echo "Build succesvol!"
echo "Run:"
echo "  ./build/ml_dsa_example"
echo "  ./build/hybrid_example"
