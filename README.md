# 🔐 Secure Messenger — E2EE Chat in C++

A real-time **end-to-end encrypted** (E2EE) messaging application written in **C++17**, using industry-standard cryptographic protocols. Even the server cannot read your messages.

---

## ✨ Features

- 🔑 **ECDH Key Exchange** — P-256 curve (NIST standard) for secure shared secret establishment
- 🧪 **HKDF Key Derivation** — SHA-256 based derivation of a uniform 256-bit AES key
- 🛡️ **AES-256-GCM Encryption** — Authenticated encryption guaranteeing both confidentiality and integrity
- 💬 **Real-time messaging** — Full-duplex communication using POSIX sockets
- 🧵 **Multi-threaded** — Simultaneous send/receive via `std::thread`
- 🪟 **Cross-platform** — Windows (Winsock2) and Linux/macOS support

---

## 🔐 How E2EE Works

```
Alice                              Bob
  |                                 |
  |--- generates ECDH key pair      |--- generates ECDH key pair
  |                                 |
  |-------- send pubKey_A --------->|
  |<------- send pubKey_B ----------|
  |                                 |
  |  sharedSecret = privA × pubB    |  sharedSecret = privB × pubA
  |         (same result both sides, never transmitted)
  |                                 |
  |  aesKey = HKDF(sharedSecret)    |  aesKey = HKDF(sharedSecret)
  |                                 |
  |=== AES-256-GCM encrypted messages ===|
```

The shared secret is **never transmitted** over the network. The server only sees encrypted bytes.

---

## 🏗️ Project Structure

```
SecureMessenger/
├── CMakeLists.txt
├── include/
│   ├── AESCipher.h
│   ├── CryptoEngine.h
│   ├── EncryptedMessage.h
│   ├── KeyPair.h
│   ├── SecureChannel.h
│   ├── Server.h
│   └── User.h
├── src/
│   ├── AESCipher.cpp
│   ├── CryptoEngine.cpp
│   ├── EncryptedMessage.cpp
│   ├── KeyPair.cpp
│   ├── SecureChannel.cpp
│   ├── Server.cpp
│   ├── User.cpp
│   └── main.cpp
└── build/
```

---

## ⚙️ Prerequisites

| Tool | Version |
|------|---------|
| C++ compiler | C++17 or later |
| CMake | 3.20+ |
| OpenSSL | 3.x |
| vcpkg | latest |

### Install OpenSSL via vcpkg

```powershell
git clone https://github.com/microsoft/vcpkg.git C:/vcpkg
C:/vcpkg/bootstrap-vcpkg.bat
C:/vcpkg/vcpkg install openssl
```

---

## 🚀 Build & Run

```powershell
# 1. Create build directory
mkdir build && cd build

# 2. Configure with CMake
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake

# 3. Build
cmake --build .
```

### Start a conversation

```powershell
# Terminal 1 — listener (Salah)
.\messenger.exe --listen 9090

# Terminal 2 — connector (Ahmed)
.\messenger.exe --connect 127.0.0.1 9090
```

Once connected, both sides will see:
```
=== Canal securise etabli ! ===
Tape tes messages (Ctrl+C pour quitter)
```

---

## 🧵 Architecture

```
Thread 1 — sendLoop              Thread 2 — receiveLoop
──────────────────────           ──────────────────────
waits for keyboard input         waits for network data
→ encrypts with AES-GCM          → decrypts with AES-GCM
→ sends over socket              → displays message
→ repeats                        → repeats

        shared std::mutex (coutMutex) prevents mixed output
```

---

## 🔒 Cryptographic Details

| Component | Algorithm | Parameters |
|-----------|-----------|------------|
| Key Exchange | ECDH | P-256 (NID_X9_62_prime256v1) |
| Key Derivation | HKDF | SHA-256, 32-byte output |
| Encryption | AES-GCM | 256-bit key, 96-bit IV, 128-bit auth tag |
| Library | OpenSSL | 3.6.2 |

Each message uses a **freshly generated random IV** (nonce), ensuring that encrypting the same plaintext twice produces different ciphertext.

---

## ⚠️ Known Limitations

| Limitation | Future Solution |
|------------|----------------|
| No Perfect Forward Secrecy per message | Ephemeral ECDH per session |
| No identity verification (MITM risk) | Public key certificates / signatures |
| AES key lives in RAM | Secure enclaves (SGX, ARM TrustZone) |
| Not quantum-resistant | Replace ECDH with CRYSTALS-Kyber |
| No group messaging | Sender Keys (Signal protocol) |
| No message persistence | Local encrypted database |

---

## 📚 References

- [NIST SP 800-38D](https://csrc.nist.gov/publications/detail/sp/800-38d/final) — GCM specification
- [RFC 7748](https://www.rfc-editor.org/rfc/rfc7748) — Elliptic Curves for Diffie-Hellman
- [RFC 5869](https://www.rfc-editor.org/rfc/rfc5869) — HKDF specification
- [OpenSSL EVP Documentation](https://wiki.openssl.org/index.php/EVP_Key_Agreement)
- [The Double Ratchet Algorithm](https://signal.org/docs/specifications/doubleratchet/) — Signal protocol

---

## 👨‍💻 Author

**AbdelmomenMoula** — Built as a deep dive into applied cryptography and secure systems programming in C++.

---

## 📄 License

This project is for educational purposes. Feel free to fork and extend.
