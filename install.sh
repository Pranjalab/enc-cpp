#!/bin/bash
set -e

echo "🚀 Installing ENC..."


# Ask for sudo password upfront
sudo -v


 # Ensure libsecret-tools is available
if ! command -v secret-tool &> /dev/null; then
    echo "🔍 libsecret-tools not found. Installing..."
    if command -v apt &> /dev/null; then
        sudo apt update
        sudo apt install -y libsecret-tools
    else
        echo "❌ Could not determine your package manager. Please install libsecret-tools manually."
        exit 1
    fi
fi

# Ensure a Secret Service is available or install one
if ! gnome-keyring-daemon --version >/dev/null 2>&1 && ! kwalletd5 --version >/dev/null 2>&1; then
    echo "⚠️ No GNOME Keyring or KWallet installation found."
    echo "Attempting to install GNOME Keyring..."

    if command -v apt &> /dev/null; then
        sudo apt update
        sudo apt install -y gnome-keyring dbus-user-session
        echo "Installing libsecret-tools..."
        sudo apt update
        sudo apt install -y libsecret-tools
    elif command -v dnf &> /dev/null; then
        sudo dnf install -y gnome-keyring
    elif command -v pacman &> /dev/null; then
        sudo pacman -Sy --noconfirm gnome-keyring
    else
        echo "❌ Could not determine your package manager. Please install GNOME Keyring or KWallet manually."
        exit 1
    fi

    echo "✅ GNOME Keyring installed. Please restart your session or run: eval \$(gnome-keyring-daemon --start)"
    exit 1
fi



# Parse flags
REBUILD=false
for arg in "$@"; do
    case $arg in
        --build|-b)
        REBUILD=true
        shift
        ;;
    esac
done

# Rebuild if --build or -b flag is provided
if [ "$REBUILD" = true ]; then
    echo "🔄 Rebuilding project: removing existing build directory..."
    rm -rf build
fi

# Build the binary if not already built
if [ ! -f "./build/enc" ]; then
    echo "Building ENC..."
    mkdir -p build
    cd build
    cmake ..
    make
    cd ..
fi

# Install binary
sudo cp ./build/enc /usr/local/bin/enc
sudo chmod +x /usr/local/bin/enc
echo "✅ Installed binary to /usr/local/bin/enc"

# Install shell function
sudo mkdir -p /etc/profile.d
sudo cp ./scripts/enc.sh /etc/profile.d/enc.sh
sudo chmod +x /etc/profile.d/enc.sh
echo "✅ Installed shell function to /etc/profile.d/enc.sh"

# Add to user's shell config (optional)
if [[ -f "$HOME/.bashrc" ]]; then
    if ! grep -q "enc.sh" "$HOME/.bashrc"; then
        echo "source /etc/profile.d/enc.sh" >> "$HOME/.bashrc"
        echo "✅ Added ENC to .bashrc"
    fi
fi

if [[ -f "$HOME/.zshrc" ]]; then
    if ! grep -q "enc.sh" "$HOME/.zshrc"; then
        echo "source /etc/profile.d/enc.sh" >> "$HOME/.zshrc"
        echo "✅ Added ENC to .zshrc"
    fi
fi

 # Ask the user if they want to setup ENC now
read -p "Do you want to setup ENC now? (y/n): " choice
if [[ "$choice" == "y" || "$choice" == "Y" ]]; then
    echo "🔧 Running ENC setup..."
    /usr/local/bin/enc setup || { echo "❌ ENC setup failed during installation."; exit 1; }
else
    echo "⚠️  Skipping ENC setup. You can run 'enc setup' later manually."
fi

echo "🎉 ENC installed successfully! Restart your terminal or run: source ~/.bashrc"