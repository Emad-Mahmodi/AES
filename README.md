# AES — Modern C++20 Cryptography Project

A clean educational implementation of AES-128/192/256 with CBC, CTR and GCM support, CLI tooling, TCP client/server examples, tests and CMake.

> **Security notice:** the custom implementation is intended for learning and experimentation. For production cryptography, prefer a mature audited library such as OpenSSL/libsodium and a safe protocol.

## Features

- AES-128 / AES-192 / AES-256
- Block encryption/decryption
- CBC with PKCS#7 padding
- CTR
- GCM with authentication tag
- Hex input/output
- C++20
- CMake + CMake Presets
- CLI
- TCP client/server example
- NIST-style known-answer tests

## Build

```bash
cmake --preset debug
cmake --build --preset debug
ctest --preset debug
```

Or:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## CLI

```bash
./build/bin/aes_cli encrypt \
  --key 000102030405060708090a0b0c0d0e0f \
  --data 00112233445566778899aabbccddeeff \
  --mode ECB
```

For CBC/CTR provide a 16-byte IV/counter:

```bash
./build/bin/aes_cli encrypt \
  --key 000102030405060708090a0b0c0d0e0f \
  --data 48656c6c6f \
  --mode CBC \
  --iv 00000000000000000000000000000000
```

## Client / Server

Terminal 1:

```bash
./build/bin/aes_server 9000
```

Terminal 2:

```bash
./build/bin/aes_client 127.0.0.1 9000
```

The current client/server pair is a networking skeleton. A production protocol should add authenticated framing, key establishment, replay protection, versioning, length-prefixing and timeouts.

## Project layout

- `include/` public headers
- `src/` cryptographic implementation
- `apps/cli` command-line utility
- `apps/client` TCP client
- `apps/server` TCP server
- `tests/` known-answer and mode tests

## License

MIT
