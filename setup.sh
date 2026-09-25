#/bin/bash!
set -eu

# Add user to serial permissions
sudo usermod -a -G uucp,dialout $USER

# Install Arduino cli
sudo pacman -S arduino-cli

# Install Studuino hardware definition
arduino-cli config init
