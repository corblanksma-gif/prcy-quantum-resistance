cmake_minimum_required(VERSION 3.10)
project(ml_dsa_example)

set(CMAKE_CXX_STANDARD 17)

find_package(liboqs REQUIRED)

add_executable(ml_dsa_example ml_dsa_example.cpp)
target_link_libraries(ml_dsa_example PRIVATE OQS::oqs)
