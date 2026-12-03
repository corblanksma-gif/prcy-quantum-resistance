#!/bin/bash
# Simpel script om de voorbeelden te bouwen en te draaien
# Vereist: liboqs geïnstalleerd (zie README)

set -e

echo "=== Building examples ==="
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
cd ..

echo ""
echo "=== Running ML-DSA example ==="
./build/ml_dsa_example

echo ""
echo "=== Running hybrid example (if available) ==="
if [ -f ./build/hybrid_example ]; then
  ./build/hybrid_example
elif [ -f ./examples/hybrid_liboqs_only.cpp ]; then
  echo "Building pure-liboqs hybrid..."
  g++ -std=c++17 examples/hybrid_liboqs_only.cpp -loqs -o /tmp/hybrid_liboqs
  /tmp/hybrid_liboqs
fi

echo ""
echo "Done."
