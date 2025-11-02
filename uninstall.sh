#!/bin/bash
set -e

echo "🗑 Uninstalling ENC..."

# Remove binary
sudo rm -f /usr/local/bin/enc

# Remove shell function
sudo rm -f /etc/profile.d/enc.sh

# Remove from .bashrc/.zshrc
sed -i '/enc.sh/d' "$HOME/.bashrc" 2>/dev/null || true
sed -i '/enc.sh/d' "$HOME/.zshrc" 2>/dev/null || true

# Ask if user wants to remove working directory and warn them about data loss
echo "⚠️  WARNING: Removing the working directory will permanently delete all encrypted projects and data!"
read -p "Do you also want to remove the ENC working directory? (y/n): " choice

# Determine work directory location (XDG standard)
workDir="${XDG_DATA_HOME:-$HOME/.local/share}/enc"

if [[ "$choice" == "y" || "$choice" == "Y" ]]; then
    echo "🗑 Removing working directory at: $workDir"
    sudo rm -rf "$workDir"
    echo "✅ Working directory removed."
else
    echo "⚠️  Skipping removal of working directory at: $workDir"
fi

echo "✅ ENC uninstalled successfully."