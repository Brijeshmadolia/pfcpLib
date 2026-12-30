# Specify the minimum required version of CMake
cmake_minimum_required(VERSION 3.10)

# Define the project name and programming language
project(HelloWorld CXX)

# Set the C++ standard (e.g., C++17 or C++23)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add compiler warnings (similar to -Wall in your Makefile)
add_compile_options(-Wall -Wextra)

# Define the executable target and its source files
add_executable(pfcp main.cpp "include/PfcpAssociationSetupRequest.h" "include/EncoderBase.h" "include/DecoderBase.h" "include/CommonEnums.h" "include/CommonStructs.h" "include/CommonClass.h" "include/MessageBase.h" "include/PfcpAssociationSetupResponse.h" "include/PfcpHeartBeatRequest.h" "include/PfcpHeartBeatResponse.h"   "include/PfcpSessionEstablishmentRequest.h" "include/PfcpSessionEstablishmentResponse.h")