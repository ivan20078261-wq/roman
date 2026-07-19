<div align="center">

# roman

**Listador de archivos para la terminal con iconos y colores**

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](#)
[![Platform](https://img.shields.io/badge/Platform-Manjaro%20%7C%20Arch%20Linux-green.svg)](#)
[![Language](https://img.shields.io/badge/Language-C%2B%2B17-purple.svg)](#)

---

</div>

## Instalación

Copia y pega este comando en tu terminal:

```bash
curl -sL https://raw.githubusercontent.com/ivan20078261-wq/roman/main/install_roman.sh | bash
```

### Instalación manual

```bash
git clone https://github.com/ivan20078261-wq/roman.git
cd roman
chmod +x install_roman.sh
./install_roman.sh
```

### Requisitos

- Manjaro o Arch Linux
- `cmake`, `gcc` y `git` (el script los instala automáticamente)

---

## Uso

```bash
roman                  # Archivos del directorio actual
roman ./src            # Archivos de una ruta específica
roman --arbol          # Vista en formato árbol
roman --ayuda          # Información de ayuda
```

### Ejemplos

```bash
# Listar archivos del directorio actual
roman

# Listar archivos de /home
roman /home

# Ver estructura de proyecto en árbol
roman --arbol

# Ver ayuda
roman --ayuda
```

---

## Desinstalar

```bash
sudo rm /usr/local/bin/roman
```

---

## Licencia

MIT
