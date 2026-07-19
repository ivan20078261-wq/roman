#include <chrono>
#include <filesystem>
#include <iostream>
#include <string>
#include <thread>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cstring>

#include <fstream>
namespace fs = std::filesystem;


bool terminalBlack;

void colorTerminal() {
    // 1. Intentar COLORFGBG
    char *colorfgbg = getenv("COLORFGBG");
    if (colorfgbg != NULL) {
        char *token = strrchr(colorfgbg, ';');
        if (token != NULL) {
            int bg = atoi(token + 1);
            terminalBlack = (bg >= 0 && bg <= 6);
            return;
        }
    }
    // 2. Leer config guardada
    std::ifstream config(std::string(getenv("HOME")) + "/.config/roman/config");
    std::string linea;
    if (config.is_open() && std::getline(config, linea)) {
        terminalBlack = (linea == "dark");
        return;
    }
    // 3. Preguntar y guardar
    std::string respuesta;
    do {
        std::cout << "No se pudo detectar el color del terminal." << std::endl;
        std::cout << "¿Tu terminal tiene fondo oscuro o claro? (dark/light): " << std::flush;
        if (!(std::cin >> respuesta)) {
            terminalBlack = true;
            return;
        }
    } while (respuesta != "dark" && respuesta != "light");
    terminalBlack = (respuesta == "dark");
    std::string configDir = std::string(getenv("HOME")) + "/.config/roman";
    system(("mkdir -p " + configDir).c_str());
    std::ofstream out(configDir + "/config");
    if (out.is_open()) {
        out << respuesta << std::endl;
    }
}
struct paletaColores {
    std::string titulo;
    std::string subAcento;    // para "Uso:", "Ejemplo:"
    std::string comando;      // para comandos en ayuda
    std::string ejemplo;      // para ejemplos en ayuda
    std::string archivo;      // para archivos en el listado
    std::string carpeta;      // para carpetas en el listado
    std::string otro;         // para tipo desconocido
    std::vector<std::string> arbol; // 6 colores para el árbol
};
paletaColores paletaOscura =  {
    "\033[38;5;140m", "\033[38;5;115m", "\033[38;5;115m",
    "\033[38;5;110m", "\033[38;5;150m", "\033[38;5;150m",
    "\033[38;5;223m",
    {   "\033[38;5;205m", "\033[38;5;208m", "\033[38;5;11m",
        "\033[38;5;10m",  "\033[38;5;14m",  "\033[38;5;13m"
    }
};
paletaColores paletaClara = {
    "\033[38;5;90m",  "\033[38;5;94m",  "\033[38;5;94m",
    "\033[38;5;99m",  "\033[38;5;22m",  "\033[38;5;22m",
    "\033[38;5;124m",
    {   "\033[38;5;175m", "\033[38;5;180m", "\033[38;5;186m",
        "\033[38;5;115m", "\033[38;5;110m", "\033[38;5;140m"
    }

};
void clip(const std::string &texto){
    std::string cmd;
    if (getenv("WAYLAND_DISPLAY")) {
    cmd = "wl-copy";
    }else{
        cmd = "xclip -selection clipboard";
    };
    FILE *pipe = popen(cmd.c_str(), "w");
    if (!pipe) {
        std::cout << "✗ Error: instala "
                       << (getenv("WAYLAND_DISPLAY") ? "wl-clipboard" : "xclip")
                       << std::endl;
             return;
    };
    fwrite(texto.c_str(),1, texto.size(), pipe);
    int status = pclose(pipe);
    if (status == 0){
           std::cout << "✓ Copiado: " << texto << std::endl;
    } else{
           std::cout << "✗ Error al copiar" << std::endl;
    }
}
void escritor(const std::string &texto, int delay = 10000) {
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
void arbol(const fs::path &ruta, const std::string prefijo, int profundidad, const paletaColores &paleta) {
    std::vector<fs::directory_entry> entradas;
    for (const auto &entry : fs::directory_iterator(ruta)) {
        entradas.push_back(entry);
    };

    std::string color = paleta.arbol[profundidad % 6];
    for (int i = 0; i < entradas.size(); i++) {
        bool esUltimo = (i == entradas.size() - 1);
        std::string conector = esUltimo ? "└── " : "├── ";
        std::string nombre = entradas[i].path().filename().string();

        if (fs::is_directory(entradas[i])) {
            std::cout << prefijo << conector << color << "\uf115 " << nombre
                      << "\033[0m" << std::endl;
            std::string nuevoPrefijo = prefijo + (esUltimo ? "    " : "│   ");
            arbol(entradas[i].path(), nuevoPrefijo, profundidad + 1, paleta);
        } else {
            std::cout << prefijo << conector << color << encontrarIcono(nombre) << " "
                      << nombre << "\033[0m" << std::endl;
        }
    }
}
void ayuda(const paletaColores &paleta) {
    std::cout << paleta.titulo << "roman" << "\033[0m"
              << " - Listador de archivos para la terminal" << std::endl;
    std::cout << std::endl;

    std::cout << paleta.subAcento<< "Uso:" << "\033[0m" << std::endl;
    std::cout << "  " << paleta.comando<< "roman [ruta]"
              << "\033[0m"
              << "              Muestra los archivos en la ruta indicada"
              << std::endl;
    std::cout << "  " << paleta.comando << "roman --arbol [ruta]"
              << "\033[0m"
              << "      Muestra los archivos en formato de árbol" << std::endl;
    std::cout << "  " << paleta.comando<< "roman --ayuda"
               << "\033[0m"
               << "         Muestra esta información de ayuda" << std::endl;
    std::cout << "  " << paleta.comando << "roman --copiar <archivo>"
               << "\033[0m"
               << "  Copia la ruta absoluta al portapapeles" << std::endl;
    std::cout << std::endl;

    std::cout << paleta.subAcento<< "Ejemplo:" << "\033[0m" << std::endl;

    std::cout << "  " << paleta.ejemplo<< "roman ./src" << "\033[0m"
              << std::endl;
}
int main(int argc, char *argv[]) {
    colorTerminal();
    bool modoArbol = false;
    bool mostrar = false;
    std::string ruta = "./";
    paletaColores paleta = terminalBlack ? paletaOscura : paletaClara;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "--arbol") {
            arbol(ruta, "", 0, paleta);


            modoArbol = true;
        } else if (arg == "--ayuda") {
            ayuda(paleta);
            mostrar = true;
        }else if (arg == "--copiar") {
            if (i + 1 < argc) {
                   i++;
                   clip(fs::absolute(argv[i]).string());
                   mostrar = true;
            };
        }else {
            ruta = arg;
        }
    }
    if (fs::exists(ruta) && fs::is_directory(ruta) && modoArbol == false &&
            mostrar == false) {
        int archivos = 0, carpeta = 0;
        for (const auto &entry : fs::directory_iterator(ruta)) {
            auto nombreArchivo = entry.path().filename().string();
            if (fs::is_regular_file(entry)) {
                std::cout << paleta.archivo;


                escritor(encontrarIcono(nombreArchivo) + " " + nombreArchivo, 3000);
                std::cout << "\033[0m";
            } else if (fs::is_directory(entry)) {
                escritor("\ue613 " + nombreArchivo, 3000);
            } else {
                std::cout << "|OTRO| " << paleta.otro<< nombreArchivo
                          << std::endl;
            };
        }
    }
    return 0;
}
