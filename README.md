# CryptoClutch
Author(s): Saurabh Srivastava
Email: saurabh636@gmail.com

CryptoClutch is a C++14 Bitcoin mining client (Educational BTC mining, originally written in 2016) that interacts with a Bitcoin node via JSON-RPC. It demonstrates the core mechanics of Bitcoin mining, including block template retrieval, header assembly, and proof-of-work calculation using SHA-256.

## Project Overview

- **Language:** C++14
- **RPC Interface:** JSON-RPC (via `libjson-rpc-cpp`)
- **Cryptography:** Custom SHA-256 and Double SHA-256 implementations.
- **Workflow:**
    1. Connects to a Bitcoin daemon (`bitcoind`).
    2. Retrieves a block template using `getblocktemplate`.
    3. Assembles block headers with varying nonces.
    4. Performs double SHA-256 hashing to find a hash below the difficulty target.

## Compilation

The project includes a Python automation script that downloads, compiles, and links all necessary dependencies (`jsoncpp` and `libjson-rpc-cpp`) locally.

### Prerequisites

Ensure you have the following installed on your system:
- `g++` (supporting C++14)
- `cmake`
- `make`
- `git`
- `libcurl4-openssl-dev` (or equivalent `libcurl` development headers)

### Build Instructions

Run the following command in the project root:

```bash
python3 build_and_compile.py
```

This script will:
1. Create `deps/`, `build/`, and `install/` directories.
2. Clone and build `jsoncpp` and `libjson-rpc-cpp` locally.
3. Compile the `CryptoClutch` binary and link it against the local dependencies.

## Running and Testing

To run the client, you need a running Bitcoin daemon (`bitcoind`) with RPC enabled.

### Local Testing (Regtest)

1. **Start bitcoind:**
   ```bash
   ./bitcoind -regtest -daemon
   ```

2. **Configure Credentials:**
   The default credentials in `main.cpp` are:
   - **User:** `uname`
   - **Password:** `password`
   - **Host:** `127.0.0.1:8332`

3. **Run CryptoClutch:**
   ```bash
   ./CryptoClutch
   ```

## Development Status

This is a functional prototype intended for educational purposes and local network testing. It is optimized for clarity of the mining algorithm rather than high-performance production mining.
