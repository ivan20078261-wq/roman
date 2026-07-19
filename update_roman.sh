#!/bin/bash
set -e
REPO_DIR="$HOME/roman"
echo "=== Actualizando roman ==="
# Si no existe el repo, clonarlo
if [ ! -d "$REPO_DIR" ]; then
    echo "Clonando repositorio..."
    git clone git@github.com:ivan20078261-wq/roman.git "$REPO_DIR"
fi
# Entrar al repo
cd "$REPO_DIR"
# Pull de los últimos cambios
echo "Descargando cambios..."
git pull
# Compilar
echo "Compilando..."
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
# Instalar
echo "Instalando..."
sudo cp roman /usr/local/bin/roman
echo ""
echo "=== ¡roman actualizado! ==="
