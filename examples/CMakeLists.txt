cmake_minimum_required(VERSION 3.10)
project(prcy_quantum_examples)

set(CMAKE_CXX_STANDARD 17)

find_package(liboqs REQUIRED)

# Basis ML-DSA example
add_executable(ml_dsa_example ml_dsa_example.cpp)
target_link_libraries(ml_dsa_example PRIVATE OQS::oqs)

# Pure-liboqs hybrid (twee ML-DSA signatures)
add_executable(hybrid_liboqs_only hybrid_liboqs_only.cpp)
target_link_libraries(hybrid_liboqs_only PRIVATE OQS::oqs)

# Optioneel: hybrid met ECDSA (alleen als OpenSSL beschikbaar is)
find_package(OpenSSL)
if(OpenSSL_FOUND)
  add_executable(hybrid_example hybrid_signature_example.cpp)
  target_link_libraries(hybrid_example PRIVATE OQS::oqs OpenSSL::Crypto)
endif()
