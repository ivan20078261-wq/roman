#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <sys/ioctl.h>
#include <thread>
#include <unistd.h>
#include <vector>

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
    std::cout << "¿Tu terminal tiene fondo oscuro o claro? (dark/light): "
              << std::flush;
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
  std::string subAcento;          // para "Uso:", "Ejemplo:"
  std::string comando;            // para comandos en ayuda
  std::string ejemplo;            // para ejemplos en ayuda
  std::string archivo;            // para archivos en el listado
  std::string carpeta;            // para carpetas en el listado
  std::string otro;               // para tipo desconocido
  std::vector<std::string> arbol; // 6 colores para el árbol
};
paletaColores paletaOscura = {"\033[38;5;140m",
                              "\033[38;5;115m",
                              "\033[38;5;115m",
                              "\033[38;5;110m",
                              "\033[38;5;150m",
                              "\033[38;5;150m",
                              "\033[38;5;223m",
                              {"\033[38;5;205m", "\033[38;5;208m",
                               "\033[38;5;11m", "\033[38;5;10m",
                               "\033[38;5;14m", "\033[38;5;13m"}};
paletaColores paletaClara = {
    "\033[38;5;90m",
    "\033[38;5;94m",
    "\033[38;5;94m",
    "\033[38;5;99m",
    "\033[38;5;22m",
    "\033[38;5;22m",
    "\033[38;5;124m",
    {"\033[38;5;175m", "\033[38;5;180m", "\033[38;5;186m", "\033[38;5;115m",
     "\033[38;5;110m", "\033[38;5;140m"}

};
void clip(const std::string &texto) {
  std::string cmd;
  if (getenv("WAYLAND_DISPLAY")) {
    cmd = "wl-copy";
  } else {
    cmd = "xclip -selection clipboard";
  };
  FILE *pipe = popen(cmd.c_str(), "w");
  if (!pipe) {
    std::cout << "✗ Error: instala "
              << (getenv("WAYLAND_DISPLAY") ? "wl-clipboard" : "xclip")
              << std::endl;
    return;
  };
  fwrite(texto.c_str(), 1, texto.size(), pipe);
  int status = pclose(pipe);
  if (status == 0) {
    std::cout << "Copiado: " << texto << std::endl;
  } else {
    std::cout << "Error al copiar" << std::endl;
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

int anchoTerminal() {
  struct winsize ws;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == 0) {
    return ws.ws_col;
  }
  // Fallback: 80 columnas
  return 80;
}

int anchoVisual(const std::string &s) {
  int cols = 0;
  for (unsigned char c : s) {
    if ((c & 0xC0) != 0x80)
      cols++;
  }
  return cols;
}
void arbol(const fs::path &ruta, const std::string prefijo, int profundidad,
           const paletaColores &paleta) {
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

  std::cout << paleta.subAcento << "Uso:" << "\033[0m" << std::endl;
  std::cout << "  " << paleta.comando << "roman [ruta]"
            << "\033[0m"
            << "              Muestra los archivos en la ruta indicada"
            << std::endl;
  std::cout << "  " << paleta.comando << "roman --arbol [ruta]"
            << "\033[0m"
            << "      Muestra los archivos en formato de árbol" << std::endl;
  std::cout << "  " << paleta.comando << "roman --tabla [ruta]"
            << "\033[0m"
            << "      Muestra los archivos en tabla con detalles" << std::endl;
  std::cout << "  " << paleta.comando << "roman --ayuda"
            << "\033[0m"
            << "         Muestra esta información de ayuda" << std::endl;
  std::cout << "  " << paleta.comando << "roman --copiar <archivo>"
            << "\033[0m"
            << "  Copia la ruta absoluta al portapapeles" << std::endl;
  std::cout << std::endl;

  std::cout << paleta.subAcento << "Ejemplo:" << "\033[0m" << std::endl;

  std::cout << "  " << paleta.ejemplo << "roman ./src" << "\033[0m"
            << std::endl;
}

std::string tamañoLegible(uintmax_t bytes) {
  const char *unidad[] = {"B", "KB", "MB", "GB", "TB"};
  int i = 0;
  double syze = bytes;
  while (syze >= 1024 && i < 4) {
    syze /= 1024;
    i++;
  }
  std::ostringstream oss;
  if (i == 0) {
    oss << syze << " B";
  } else {
    oss << std::fixed << std::setprecision(1) << syze << " " << unidad[i];
  };
  return oss.str();
}

std::string permisos(const fs::directory_entry &entry) {
  fs::perms p = entry.status().permissions();
  std::string r = "";
  r += (p & fs::perms::owner_read) != fs::perms::none ? "r" : "-";
  r += (p & fs::perms::owner_write) != fs::perms::none ? "w" : "-";
  r += (p & fs::perms::owner_exec) != fs::perms::none ? "x" : "-";
  r += (p & fs::perms::group_read) != fs::perms::none ? "r" : "-";
  r += (p & fs::perms::group_write) != fs::perms::none ? "w" : "-";
  r += (p & fs::perms::group_exec) != fs::perms::none ? "x" : "-";
  r += (p & fs::perms::others_read) != fs::perms::none ? "r" : "-";
  r += (p & fs::perms::others_write) != fs::perms::none ? "w" : "-";
  r += (p & fs::perms::others_exec) != fs::perms::none ? "x" : "-";
  return r;
}

std::string fechaMod(const fs::directory_entry &entry) {
  auto ftime = entry.last_write_time();
  auto sctp = std::chrono::time_point_cast<std::chrono::system_clock::duration>(
      ftime - fs::file_time_type::clock::now() +
      std::chrono::system_clock::now());
  std::time_t tt = std::chrono::system_clock::to_time_t(sctp);
  std::tm *tm = std::localtime(&tt);
  char buf[20];
  std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", tm);
  return std::string(buf);
}

struct gitInfo {
  bool enRepo;
  char estado;
};

gitInfo obtenerGit(const fs::path &ruta) {
  gitInfo info = {false, '?'};
  fs::path padre = ruta.parent_path();
  while (!padre.empty() && padre != padre.parent_path()) {
    if (fs::exists(padre / ".git")) {
      info.enRepo = true;
      fs::path rel = fs::relative(ruta, padre);
      std::string cmd = "git -C \"" + padre.string() +
                        "\" status --porcelain -- \"" + rel.string() +
                        "\" 2>/dev/null | head -1";
      FILE *pipe = popen(cmd.c_str(), "r");
      if (pipe) {
        char buf[64];
        if (fgets(buf, sizeof(buf), pipe)) {
          if (strlen(buf) >= 3)
            info.estado = buf[1];
        }
        pclose(pipe);
      }
      if (info.estado == '?') {
        std::string cmd2 = "git -C \"" + padre.string() +
                           "\" ls-files --error-unmatch \"" + rel.string() +
                           "\" >/dev/null 2>&1";
        int r = system(cmd2.c_str());
        if (r == 0)
          info.estado = ' ';
      }
      break;
    }
    padre = padre.parent_path();
  }
  return info;
}

void tabla(const fs::path &ruta, const paletaColores &paleta) {
  std::vector<fs::directory_entry> entradas;
  for (const auto &entry : fs::directory_iterator(ruta)) {
    entradas.push_back(entry);
  }
  std::sort(entradas.begin(), entradas.end(),
            [](const fs::directory_entry &a, const fs::directory_entry &b) {
              bool aDir = fs::is_directory(a);
              bool bDir = fs::is_directory(b);
              if (aDir != bDir)
                return aDir > bDir;
              return a.path().filename().string() <
                     b.path().filename().string();
            });

  int anchoNombre = 6;
  int anchoTam = 6;
  int anchoPerm = 11;
  int anchoFecha = 16;

  struct Fila {
    std::string icono, nombre, tam, perm, fecha, git;
    std::string colorGit;
  };
  std::vector<Fila> filas;

  for (const auto &entry : entradas) {
    std::string nombre = entry.path().filename().string();
    std::string icono;
    if (fs::is_directory(entry)) {
      icono = "\uf115";
    } else {
      icono = encontrarIcono(nombre);
    }

    std::string tam;
    if (fs::is_regular_file(entry)) {
      tam = tamañoLegible(entry.file_size());
    } else {
      tam = "-";
    }

    std::string perm = permisos(entry);
    std::string fec = fechaMod(entry);

    fs::path rutaAbs = fs::absolute(entry.path());
    gitInfo g = obtenerGit(rutaAbs);
    std::string gitEstado;
    std::string colorGit;
    if (g.enRepo) {
      switch (g.estado) {
      case 'M':
        gitEstado = "modificado";
        colorGit = "\033[38;5;208m";
        break;
      case 'A':
        gitEstado = "nuevo";
        colorGit = "\033[38;5;10m";
        break;
      case 'D':
        gitEstado = "eliminado";
        colorGit = "\033[38;5;196m";
        break;
      case '?':
        gitEstado = "sin track";
        colorGit = "\033[38;5;243m";
        break;
      case ' ':
        gitEstado = "limpio";
        colorGit = "\033[38;5;245m";
        break;
      default:
        gitEstado = "cambiado";
        colorGit = "\033[38;5;11m";
        break;
      }
    } else {
      gitEstado = "-";
      colorGit = "\033[38;5;240m";
    }

    if ((int)anchoVisual(nombre) + 2 > anchoNombre)
      anchoNombre = anchoVisual(nombre) + 2;
    if ((int)tam.size() > anchoTam)
      anchoTam = tam.size();
    if ((int)gitEstado.size() > anchoPerm)
      anchoPerm = gitEstado.size();

    filas.push_back({icono, nombre, tam, perm, fec, gitEstado, colorGit});
  }

  std::string sep = "\033[38;5;240m";
  for (int i = 0; i < anchoNombre + anchoTam + anchoPerm + anchoFecha + 9; i++)
    sep += "─";
  sep += "\033[0m";

  std::cout << std::endl;
  std::cout << sep << std::endl;
  std::cout << paleta.subAcento << " NOMBRE"
            << "\033[0m";
  std::cout << std::string(anchoNombre - 6, ' ');
  std::cout << paleta.subAcento << "TAMAÑO"
            << "\033[0m";
  std::cout << std::string(anchoTam - 5, ' ');
  std::cout << paleta.subAcento << "GIT"
            << "\033[0m";
  std::cout << std::string(anchoPerm - 2, ' ');
  std::cout << paleta.subAcento << "FECHA MOD"
            << "\033[0m" << std::endl;
  std::cout << sep << std::endl;

  for (int i = 0; i < (int)filas.size(); i++) {
    const auto &f = filas[i];
    std::string color = paleta.arbol[i % 6];
    std::cout << " " << color << f.icono << " " << f.nombre << "\033[0m";
    int padN = anchoNombre - (anchoVisual(f.nombre) + 2);
    for (int p = 0; p < padN; p++)
      std::cout << " ";

    std::cout << " " << f.tam;
    int padT = anchoTam - f.tam.size() + 1;
    for (int p = 0; p < padT; p++)
      std::cout << " ";

    std::cout << " " << f.colorGit << f.git << "\033[0m";
    int padG = anchoPerm - f.git.size() + 1;
    for (int p = 0; p < padG; p++)
      std::cout << " ";

    std::cout << " " << f.fecha << std::endl;
  }
  std::cout << sep << std::endl;
  std::cout << std::endl;
}

int main(int argc, char *argv[]) {
  colorTerminal();
  bool modoArbol = false;
  bool modoTabla = false;
  bool mostrar = false;
  std::string ruta = "./";
  paletaColores paleta = terminalBlack ? paletaOscura : paletaClara;
  for (int i = 1; i < argc; i++) {
    std::string arg = argv[i];
    if (arg == "--arbol") {
      modoArbol = true;
    } else if (arg == "--tabla") {
      modoTabla = true;
    } else if (arg == "--ayuda") {
      ayuda(paleta);
      mostrar = true;
    } else if (arg == "--copiar") {
      if (i + 1 < argc) {
        i++;
        clip(fs::absolute(argv[i]).string());
        mostrar = true;
      };
    } else if (arg == "--info") {

    } else {
      ruta = arg;
    }
  }
  if (modoArbol) {
    arbol(ruta, "", 0, paleta);
  } else if (modoTabla) {
    tabla(ruta, paleta);
  }
  if (fs::exists(ruta) && fs::is_directory(ruta) && modoArbol == false &&
      modoTabla == false && mostrar == false) {
    std::vector<std::pair<std::string, std::string>> entradas;
    int maxLen = 0;
    for (const auto &entry : fs::directory_iterator(ruta)) {
      auto nombre = entry.path().filename().string();
      std::string icono;
      if (fs::is_regular_file(entry))
        icono = encontrarIcono(nombre);
      else if (fs::is_directory(entry))
        icono = "\uf115";
      else
        icono = "\uf15b";
      // iconos nerd font = 1 columna visual
      int visLen = 1 + 1 + anchoVisual(nombre);
      if (visLen > maxLen)
        maxLen = visLen;
      entradas.push_back({icono, nombre});
    }

    int anchoTerm = anchoTerminal();
    int cols = std::max(1, anchoTerm / (maxLen + 2)); // +2 para padding
    cols = std::min(cols, (int)entradas.size()); // no más columnas que archivos
    int filas = (entradas.size() + cols - 1) / cols;
    for (int f = 0; f < filas; f++) {
      for (int c = 0; c < cols; c++) {
        int idx = f + c * filas;
        if (idx >= (int)entradas.size())
          break;
        std::string color = paleta.arbol[idx % 6];
        std::string celda = entradas[idx].first + " " + entradas[idx].second;
        int visCelda = 1 + 1 + anchoVisual(entradas[idx].second);
        std::cout << color << celda << "\033[0m";
        for (int p = visCelda; p < (int)maxLen + 2; p++)
          std::cout << " ";
      }
      std::cout << std::endl;
    }
  }
  return 0;
}
