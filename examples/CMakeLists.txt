cmake_minimum_required(VERSION 3.10)
project(prcy_quantum_examples)

set(CMAKE_CXX_STANDARD 17)

find_package(liboqs REQUIRED)
find_package(OpenSSL REQUIRED)

add_executable(ml_dsa_example ml_dsa_example.cpp)
target_link_libraries(ml_dsa_example PRIVATE OQS::oqs)

add_executable(hybrid_example hybrid_signature_example.cpp)
target_link_libraries(hybrid_example PRIVATE OQS::oqs OpenSSL::Crypto)
