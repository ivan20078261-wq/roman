# roman

Listador de archivos para la terminal con iconos y colores.

## Instalación en Manjaro/Arch Linux

```bash
curl -sL https://raw.githubusercontent.com/ivan20078261-wq/roman/main/install_roman.sh | bash
```

O manualmente:

```bash
git clone https://github.com/ivan20078261-wq/roman.git
cd roman
chmod +x install_roman.sh
./install_roman.sh
```

## Uso

```bash
roman              # Muestra archivos del directorio actual
roman ./src        # Muestra archivos de ./src
roman --arbol      # Muestra archivos en formato árbol
roman --ayuda      # Muestra información de ayuda
```

## Desinstalar

```bash
sudo rm /usr/local/bin/roman
```
