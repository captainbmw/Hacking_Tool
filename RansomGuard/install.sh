#!/bin/bash
echo "=== RansomGuard Installation ==="

# Compile
echo "[*] Compiling RansomGuard..."
g++ -std=c++17 -o RansomGuard RansomGuard.cpp -lpthread -O2

if [ $? -eq 0 ]; then
    echo "[✓] Compilation successful!"
    chmod +x RansomGuard
    
    # Create directories
    echo "[*] Creating directories..."
    sudo mkdir -p /var/backups/RansomGuard
    sudo mkdir -p /var/log/RansomGuard
    sudo mkdir -p /var/lib/RansomGuard/quarantine
    
    # Set permissions (if running as root)
    if [ "$EUID" -eq 0 ]; then
        chown root:root RansomGuard
        chmod 755 RansomGuard
        mv RansomGuard /usr/local/bin/
        echo "[✓] Installed to /usr/local/bin/RansomGuard"
    else
        echo "[✓] RansomGuard is ready in current directory"
        echo "    Run with: ./RansomGuard"
    fi
    
    echo ""
    echo "=== INSTALLATION COMPLETE ==="
    echo "Run 'RansomGuard' (with sudo for full features)"
    
else
    echo "[!] Compilation failed"
    exit 1
fi
