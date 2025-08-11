# ENC: Easy Encryption for Your Projects (C++ Version)

---

## 📚 Overview

**ENC** is a C++-based tool that enables you to easily encrypt and decrypt project directories, protecting your code and data from unauthorized access. It integrates seamlessly with your terminal session and automatically re-encrypts files when you log out.

---

## ✨ Features

- **Easy Encryption & Decryption**: Secure your project directories with a single command.
- **Master Password**: Access all your projects with a single master login.
- **Project-Level Security**: Each project has its own password and encryption key.
- **Seamless Terminal Integration**: Your terminal prompt updates to reflect ENC’s security context.
- **Cross-Platform & Fast**: Built with C++ for high performance and zero runtime dependencies.

### 🔮 Upcoming Features

1. **Runtime Encryption**: Load encrypted code directly into RAM without writing decrypted files to disk.
2. **gocryptfs Integration**: Directly use the gocryptfs source code, building it together with ENC.

---

## 🛠️ Prerequisites

Before building ENC, make sure you have the following installed:

- C++17 or above
- [gflags](https://gflags.github.io/gflags/)
- [protobuf](https://protobuf.dev/)
- CMake (3.10 or above)
- A Unix-like system (Linux/macOS)

---

## 🚀 Installation & Build

You can build the ENC binary with the provided `build.sh` script:

```bash
# Clone the repository
git clone https://github.com/yourusername/enc-cpp.git
cd enc-cpp

# Run the build script
./build.sh
```

The executable binary will be available at:

```
./build/enc
```

> ⚠️ **Note**: Ensure `build.sh` is executable by running `chmod +x build.sh` if required.

---

### Installing ENC

You can now install ENC system-wide using the new installer:

```bash
./install.sh
```

> Note: `install.sh` and `uninstall.sh` are now executable by default. You can run them directly without using chmod. or do chmod +x install.sh uninstall.sh.

This will:
- Build the ENC binary (if not already built)
- Install it to `/usr/local/bin`
- Install the `enc.sh` shell function to `/etc/profile.d`
- Update your `.bashrc` or `.zshrc` to source ENC automatically

Restart your terminal after running the installer.

### Uninstalling ENC

To uninstall ENC, run:

```bash
./uninstall.sh
```

> Note: `install.sh` and `uninstall.sh` are now executable by default. You can run them directly without using chmod.

This will remove:
- The ENC binary from `/usr/local/bin`
- The shell function from `/etc/profile.d`
- Any references in your shell configuration files

---

## 📝 Usage

### How ENC Changes Your Terminal Prompt

ENC integrates with your terminal to show your current security context:

- **Normal terminal**:
  ```
  (base) pranjal@server:~/projects
  ```
- **After master login**:
  ```
  [enc] (base) pranjal@server:~/projects
  ```
- **After logging into a project (e.g., project_name)**:
  ```
  [project_name] (base) pranjal@server:~/projects
  ```

This makes it easy to see whether you’re:  
✅ Outside ENC  
✅ Logged into the ENC environment  
✅ Working inside a specific encrypted project  

---

### Typical Workflow (with Prompt Changes)

1. **Start in your normal terminal session**  
   ```
   (base) pranjal@server:~/projects
   ```

2. **Log into ENC (master environment)**  
   ```bash
   ./enc --login
   ```
   Prompt updates:
   ```
   [enc] (base) pranjal@server:~/projects
   ```

3. **Initialize encryption for a project**  
   Navigate to your project directory:
   ```bash
   ./enc init .
   ```
   You will be prompted for a project name and a project password.

4. **Login to a specific project**  
   ```bash
   ./enc -p <project-name>
   ```
   Prompt updates:
   ```
   [project_name] (base) pranjal@server:~/projects
   ```

5. **Deactivate the project**  
   ```bash
   ./enc --deactivate
   ```
   Prompt returns to ENC environment:
   ```
   [enc] (base) pranjal@server:~/projects
   ```

6. **Log out entirely**  
   ```bash
   ./enc --logout
   ```
   Prompt returns to normal terminal:
   ```
   (base) pranjal@server:~/projects
   ```

---

## 🔧 Test Suite

We provide a Python-based test suite to validate CLI functionality. Run it as:

```bash
python3 ./tests/test.py
```

Tests include:

- Master login/logout
- Project initialization
- Project login/deactivation
- Session file handling

---

## 📂 Project Structure

```
enc-cpp/
├── include/         # Header files (Enc class, protobuf session headers)
├── src/             # Implementation files (cli.cc, session management)
├── build.sh         # Build script
├── tests/           # Test suite (Python)
├── build/           # Build artifacts (generated)
└── main.cc          # CLI entry point
```

---

## 🤝 Contributing

Contributions are welcome!

1. Fork the repository
2. Create a feature branch:
   ```bash
   git checkout -b feature/my-feature
   ```
3. Commit your changes:
   ```bash
   git commit -m "Added new feature"
   ```
4. Push and open a pull request

---

## 👥 Contributors

<a href="https://github.com/Pranjal-neo" align="center">
  <img src="https://github.com/Pranjal-neo.png" alt="Pranjal" width="100" height="100" style="border-radius:50%;" />
</a>  

**Pranjal Bhaskare**

---

## 🙏 Acknowledgment

ENC was inspired in part by the excellent work done by [gocryptfs](https://github.com/rfjakob/gocryptfs).  
We appreciate the open-source community and the brilliant ideas that have shaped modern encryption tools.  
Much **respect** to the gocryptfs team for their innovation and dedication.

---

## 📜 License

This project is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.

---

**ENC (C++ Version)** — Encryption made simple and seamless, so you can code without fear.