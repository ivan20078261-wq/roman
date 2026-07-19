#!/bin/bash

set -e

REPO_URL="https://github.com/ivan20078261-wq/roman.git"
INSTALL_DIR="/tmp/roman_install"

echo "========================================="
echo "  Instalador de roman"
echo "========================================="
echo ""

echo "[1/5] Instalando dependencias..."
sudo pacman -S --noconfirm cmake gcc git

echo ""
echo "[2/5] Clonando repositorio..."
rm -rf "$INSTALL_DIR"
git clone "$REPO_URL" "$INSTALL_DIR"

echo ""
echo "[3/5] Compilando..."
mkdir -p "$INSTALL_DIR/build"
cd "$INSTALL_DIR/build"
cmake ..
make -j$(nproc)

echo ""
echo "[4/5] Instalando roman en /usr/local/bin..."
sudo cp roman /usr/local/bin/roman
sudo chmod +x /usr/local/bin/roman

echo ""
echo "[5/5] Limpiando archivos temporales..."
rm -rf "$INSTALL_DIR"

echo ""
echo "========================================="
echo "  roman instalado correctamente!"
echo "========================================="
echo ""
echo "  Uso:"
echo "    roman              Muestra archivos del directorio actual"
echo "    roman ./src        Muestra archivos de ./src"
echo "    roman --arbol      Muestra archivos en formato arbol"
echo "    roman --ayuda      Muestra informacion de ayuda"
echo ""
