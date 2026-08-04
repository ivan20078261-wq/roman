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
roman [ruta]              # Muestra los archivos en la ruta indicada
roman --arbol [ruta]      # Muestra los archivos en formato de árbol
roman --tabla [ruta]      # Muestra los archivos en tabla con detalles
roman --ayuda             # Muestra información de ayuda
roman --copiar <archivo>  # Copia la ruta absoluta al portapapeles
```

### Ejemplos

```bash
# Listar archivos del directorio actual
roman

# Listar archivos de /home
roman /home

# Ver estructura de proyecto en árbol
roman --arbol

# Ver detalles en tabla (tamaño, permisos, fecha, estado git)
roman --tabla

# Copiar ruta de un archivo al portapapeles
roman --copiar ./src/main.cpp

# Ver ayuda
roman --ayuda
```

### Tabla de detalles

El modo `--tabla` muestra información extendida de cada archivo:
- **Nombre** con icono según tipo de archivo
- **Tamaño** en formato legible (B, KB, MB, GB)
- **Estado Git** (modificado, nuevo, eliminado, sin track, limpio)
- **Fecha de modificación**

### Configuración del terminal

La primera vez que ejecutes `roman`, te preguntará si tu terminal tiene fondo oscuro o claro. Esta configuración se guarda en `~/.config/roman/config` y se aplica automáticamente en futuras ejecuciones.

---

## Características

- Iconos con Nerd Font para diferentes tipos de archivos
- Colores adaptativos (tema oscuro y claro)
- Integración con Git para mostrar estado de archivos
- Copia de rutas al portapapeles (soporta Wayland y X11)
- Tabla de detalles con tamaño, permisos y fechas
- Formato árbol con colores por nivel de profundidad

---

## Desinstalar

```bash
sudo rm /usr/local/bin/roman
```

---

## Licencia

MIT
