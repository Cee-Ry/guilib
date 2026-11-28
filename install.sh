#!/bin/bash

echo "Installing..."
mkdir -p "$HOME/.local/include/"
cp -f ./include/guilib.hpp "$HOME/.local/include/"
echo "Done!"
