#!/bin/bash

set -e

REPO_NAME="roman"
GITHUB_USER="ivan20078261-wq"
REMOTE_URL="git@github.com:${GITHUB_USER}/${REPO_NAME}.git"

echo "=== Instalando dependencias en Manjaro ==="
sudo pacman -Syu --noconfirm
sudo pacman -S --noconfirm base-devel cmake git openssh

echo "=== Configurando Git ==="
if [ -z "$(git config --global user.name)" ]; then
    read -p "Ingresa tu nombre de usuario Git: " git_user
    git config --global user.name "$git_user"
fi

if [ -z "$(git config --global user.email)" ]; then
    read -p "Ingresa tu email de Git: " git_email
    git config --global user.email "$git_email"
fi

echo "=== Verificando clave SSH ==="
if [ ! -f ~/.ssh/id_ed25519 ]; then
    ssh-keygen -t ed25519 -C "$(git config --global user.email)" -f ~/.ssh/id_ed25519 -N ""
    eval "$(ssh-agent -s)"
    ssh-add ~/.ssh/id_ed25519
    echo ""
    echo "============================================"
    echo "COPIA esta clave publica y agregala en GitHub:"
    echo "(Settings > SSH and GPG keys > New SSH key)"
    echo "============================================"
    cat ~/.ssh/id_ed25519.pub
    echo ""
    read -p "Presiona ENTER cuando hayas agregado la clave en GitHub..."
else
    echo "Clave SSH ya existe."
    eval "$(ssh-agent -s)" 2>/dev/null
    ssh-add ~/.ssh/id_ed25519 2>/dev/null
fi

echo "=== Probando conexion SSH a GitHub ==="
ssh -T git@github.com || true

echo "=== Configurando repositorio local ==="
cd "$(dirname "$0")"

# Crear README.md
echo "# roman" > README.md

# Inicializar repo
git init
git branch -M main

# Crear .gitignore si no existe
if [ ! -f .gitignore ]; then
    cat > .gitignore << 'EOF'
build/
*.o
*.out
.cache/
compile_commands.json
.vscode/
.idea/
*.swp
*.swo
*~
EOF
fi

# Agregar y commitear
git add -A
git commit -m "first commit"

# Configurar remote
git remote remove origin 2>/dev/null || true
git remote add origin "$REMOTE_URL"

echo "=== Configurado. Ahora ejecuta:"
echo ""
echo "    git push -u origin main"
echo ""
echo "=== Listo ==="
