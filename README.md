#p2pchat

A simple peer-to-peer chat application written in C++ using Boost.Asio for networking.

## Features

- Direct peer-to-peer messaging without a central server
- TCP-based reliable communication
- Simple command-line interface
- Support for multiple concurrent connections

## Dependencies

- **C++20** compatible compiler (GCC 10+, Clang 10+, or MSVC 2019+)
- **CMake** 3.14 or higher
- **Boost.Asio** library

### Installing Dependencies

#### Ubuntu/Debian
```bash
sudo apt update
sudo apt install build-essential cmake libboost-all-dev
```

#### macOS (with Homebrew)
```bash
brew install cmake boost
```

#### Windows
- Install Visual Studio 2019 or later with C++ support
- Install CMake from https://cmake.org/download/
- Install Boost from https://www.boost.org/users/download/

## Building

```bash
mkdir build
cd build
cmake ..
make
```

## Usage

1. **Start the application:**
   ```bash
   ./p2pchat
   ```

2. **Enter your name and port when prompted:**
   ```
   Enter your name: Alice
   Enter your port: 8080
   ```

3. **Available commands:**
   - `/connect <ip> <port>` - Connect to another peer
   - `/quit` - Exit the program
   - Type any message to send it to all connected peers

## License

Licensed under the Apache 2.0 License.
