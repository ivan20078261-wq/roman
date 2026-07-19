#include <chrono>
#include <cstdio>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
namespace fs = std::filesystem;

void escritor(const std::string &texto, int delay = 100000) {
  for (char c : texto) {
    std::cout << c << std::flush;
    std::this_thread::sleep_for(std::chrono::microseconds(delay));
  }
  std::cout << std::endl;
}
std::string encontrarIcono(const std::string &nombre) {
  std::string encontrado = std::filesystem::path(nombre).extension().string();
  if (encontrado == ".cpp")
    return "\ue61d";

  return "\uf15b";
}
void arbol(const fs::path &ruta, const std::string prefijo, int profundidad) {
  std::vector<fs::directory_entry> entradas;
  for (const auto &entry : fs::directory_iterator(ruta)) {
    entradas.push_back(entry);
  };
  std::string colores[] = {
      "\033[38;5;175m", // rosa
      "\033[38;5;180m", // durazno
      "\033[38;5;186m", // amarillo
      "\033[38;5;115m", // menta
      "\033[38;5;110m", // celeste
      "\033[38;5;140m", // lavanda

  };
  std::string color = colores[profundidad % 6];
  for (int i = 0; i < entradas.size(); i++) {
    bool esUltimo = (i == entradas.size() - 1);
    std::string conector = esUltimo ? "└── " : "├── ";
    std::string nombre = entradas[i].path().filename().string();

    if (fs::is_directory(entradas[i])) {
      std::cout << prefijo << conector << color << "\uf115 " << nombre
                << "\033[0m" << std::endl;
      std::string nuevoPrefijo = prefijo + (esUltimo ? "    " : "│   ");
      arbol(entradas[i].path(), nuevoPrefijo, profundidad + 1);
    } else {
      std::cout << prefijo << conector << color << encontrarIcono(nombre) << " "
                << nombre << "\033[0m" << std::endl;
    }
  }
}
void ayuda() {
  std::cout << "\033[38;5;140m" << "roman" << "\033[0m"
            << " - Listador de archivos para la terminal" << std::endl;
  std::cout << std::endl;

  std::cout << "\033[38;5;140m" << "Uso:" << "\033[0m" << std::endl;
  std::cout << "  " << "\033[38;5;115m" << "roman [ruta]"
            << "\033[0m"
            << "              Muestra los archivos en la ruta indicada"
            << std::endl;
  std::cout << "  " << "\033[38;5;115m" << "roman --arbol [ruta]"
            << "\033[0m"
            << "      Muestra los archivos en formato de árbol" << std::endl;
  std::cout << "  " << "\033[38;5;115m" << "roman --ayuda"
            << "\033[0m"
            << "         Muestra esta información de ayuda" << std::endl;
  std::cout << std::endl;

  std::cout << "\033[38;5;140m" << "Ejemplo:" << "\033[0m" << std::endl;
  std::cout << "  " << "\033[38;5;110m" << "roman ./src" << "\033[0m"
            << std::endl;
}
int main(int argc, char *argv[]) {
  bool modoArbol = false;
  bool mostrar = false;
  std::string ruta = "./";
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "--arbol") {
      arbol(ruta, "", 0);

      modoArbol = true;
    } else if (arg == "--ayuda") {
      ayuda();
      mostrar = true;
    } else {
      ruta = arg;
    }
  }
  if (fs::exists(ruta) && fs::is_directory(ruta) && modoArbol == false &&
      mostrar == false) {
    int archivos = 0, carpeta = 0;
    for (const auto &entry : fs::directory_iterator(ruta)) {
      auto nombreArchivo = entry.path().filename().string();
      if (fs::is_regular_file(entry)) {
        std::cout << "\033[38;5;150m";
        escritor(encontrarIcono(nombreArchivo) + " " + nombreArchivo, 3000);
        std::cout << "\033[0m";
      } else if (fs::is_directory(entry)) {
        escritor("\ue613 " + nombreArchivo, 3000);
      } else {
        std::cout << "[Otro] " << "\033[38;5;223m" << nombreArchivo
                  << std::endl;
      };
    }
  }
  return 0;
}
