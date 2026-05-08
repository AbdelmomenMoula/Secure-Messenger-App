cmake_minimum_required(VERSION 3.20)
project(SecureMessenger)
set(CMAKE_CXX_STANDARD 17)

# Chemin vers vcpkg toolchain (adapte si vcpkg n'est pas dans C:\)
set(CMAKE_TOOLCHAIN_FILE "C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
    CACHE STRING "")

find_package(OpenSSL REQUIRED)

add_executable(messenger
    src/main.cpp
    src/EncryptedMessage.cpp
    src/KeyPair.cpp
    src/CryptoEngine.cpp
    src/AESCipher.cpp
    src/Server.cpp
    src/SecureChannel.cpp
    src/User.cpp
)


target_include_directories(messenger PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    C:/vcpkg/installed/x64-windows/include
)

target_link_directories(messenger PRIVATE
    C:/vcpkg/installed/x64-windows/lib
)

target_link_libraries(messenger PRIVATE
    OpenSSL::SSL
    OpenSSL::Crypto
    ws2_32
)
