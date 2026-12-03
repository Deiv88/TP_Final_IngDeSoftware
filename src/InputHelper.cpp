#include "../include/InputHelper.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <cstdlib>
#include <cctype>
#include <csignal>
#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#include <io.h>
#include <cstdio>

namespace {
int leerTeclaConsola() {
    int ch = _getch();
    if (ch == 3) {
        std::raise(SIGINT);
    }
    if (ch == 0 || ch == 0xE0) {
        // Consumimos el segundo codigo de tecla especial (flechas, F1-F12, etc.)
        _getch();
        return -1;
    }
    return ch;
}
} // namespace
#endif

int InputHelper::leerEntero(const std::string& prompt, int minVal, int maxVal) {
#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        while (true) {
            std::cout << prompt << std::flush;
            std::string buffer;
            while (true) {
                int ch = leerTeclaConsola();
                if (ch == -1) {
                    continue;
                }
                if (ch == '\r' || ch == '\n') {
                    if (!buffer.empty() && buffer != "-") {
                        std::cout << "\n";
                        break;
                    }
                    // Si no hay ningun numero escrito, ignoramos el Enter
                    continue;
                }
                if (ch == '\b' || ch == 127) {
                    if (!buffer.empty()) {
                        buffer.pop_back();
                        std::cout << "\b \b" << std::flush;
                    }
                    continue;
                }
                if (ch == '-' && minVal < 0 && buffer.empty()) {
                    buffer.push_back('-');
                    std::cout << '-' << std::flush;
                    continue;
                }
                if (ch >= '0' && ch <= '9' && buffer.size() < 11) {
                    buffer.push_back(static_cast<char>(ch));
                    std::cout << static_cast<char>(ch) << std::flush;
                }
            }

            try {
                long long valor = std::stoll(buffer);
                if (valor >= minVal && valor <= maxVal) {
                    return static_cast<int>(valor);
                }
                std::cout << "[Error] El valor debe estar entre " << minVal << " y " << maxVal << ".\n";
            } catch (...) {
                std::cout << "[Error] Numero fuera de rango permitido.\n";
            }
        }
    }
#endif

    std::string linea;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, linea)) {
            if (std::cin.eof()) {
                return minVal;
            }
            std::cin.clear();
            continue;
        }
        size_t ini = linea.find_first_not_of(" \t\r\n");
        if (ini == std::string::npos) {
            continue;
        }
        size_t fin = linea.find_last_not_of(" \t\r\n");
        std::string limpio = linea.substr(ini, fin - ini + 1);

        bool formatoValido = true;
        size_t idx = (limpio[0] == '-' || limpio[0] == '+') ? 1 : 0;
        if (idx == limpio.size()) {
            formatoValido = false;
        }
        for (; idx < limpio.size(); ++idx) {
            if (!std::isdigit(static_cast<unsigned char>(limpio[idx]))) {
                formatoValido = false;
                break;
            }
        }

        if (!formatoValido) {
            std::cout << "[Error] Entrada invalida. Ingrese un numero entero.\n";
            continue;
        }

        try {
            long long valor = std::stoll(limpio);
            if (valor >= minVal && valor <= maxVal) {
                return static_cast<int>(valor);
            }
            std::cout << "[Error] El valor debe estar entre " << minVal << " y " << maxVal << ".\n";
        } catch (...) {
            std::cout << "[Error] Numero fuera de rango permitido.\n";
        }
    }
}

static std::string recortarEspacios(const std::string& texto) {
    size_t primero = texto.find_first_not_of(" \t\r\n");
    if (primero == std::string::npos) {
        return "";
    }
    size_t ultimo = texto.find_last_not_of(" \t\r\n");
    return texto.substr(primero, (ultimo - primero + 1));
}

static bool esLetraUtf8Espanol(unsigned char b1, unsigned char b2) {
    if (b1 != 0xC3) {
        return false;
    }
    // á, é, í, ó, ú, ü, ñ y sus mayusculas en UTF-8
    return b2 == 0x81 || b2 == 0x89 || b2 == 0x8D || b2 == 0x91 || b2 == 0x93 || b2 == 0x9A || b2 == 0x9C ||
           b2 == 0xA1 || b2 == 0xA9 || b2 == 0xAD || b2 == 0xB1 || b2 == 0xB3 || b2 == 0xBA || b2 == 0xBC;
}

static bool esLetraCp850Espanol(unsigned char c) {
    // Letras acentuadas y ñ/Ñ en pagina de codigos 850 (consola Windows)
    return c == 0x81 || c == 0x82 || c == 0x90 || c == 0x9A || c == 0xA0 || c == 0xA1 || c == 0xA2 ||
           c == 0xA3 || c == 0xA4 || c == 0xA5 || c == 0xB5 || c == 0xD6 || c == 0xE0 || c == 0xE9;
}

static bool validarCaracteresTexto(const std::string& texto, bool permitirDigitosYGuion) {
    std::string limpio = recortarEspacios(texto);
    if (limpio.empty()) {
        return false;
    }

    bool tieneLetra = false;
    for (size_t i = 0; i < limpio.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(limpio[i]);
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) {
            tieneLetra = true;
        } else if (c == ' ' || (permitirDigitosYGuion && ((c >= '0' && c <= '9') || c == '-'))) {
            continue;
        } else if (i + 1 < limpio.size() && esLetraUtf8Espanol(c, static_cast<unsigned char>(limpio[i + 1]))) {
            tieneLetra = true;
            ++i;
        } else if (esLetraCp850Espanol(c)) {
            tieneLetra = true;
        } else {
            return false;
        }
    }
    return tieneLetra;
}

static bool esTextoNoVacio(const std::string& texto) {
    return !recortarEspacios(texto).empty();
}

static std::string leerConValidacion(const std::string& prompt,
                                     bool (*validador)(const std::string&),
                                     const std::string& msgError) {
    std::string texto;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, texto)) {
            if (std::cin.eof()) {
                return "";
            }
            std::cin.clear();
            continue;
        }
        std::string limpio = recortarEspacios(texto);
        if (validador(limpio)) {
            return limpio;
        }
        std::cout << msgError << "\n";
    }
}

bool InputHelper::esSoloLetras(const std::string& texto) {
    return validarCaracteresTexto(texto, false);
}

bool InputHelper::esSalaValida(const std::string& texto) {
    return validarCaracteresTexto(texto, true);
}

std::string InputHelper::leerTextoNoVacio(const std::string& prompt) {
    return leerConValidacion(prompt, esTextoNoVacio, "[Error] El campo no puede estar vacio.");
}

std::string InputHelper::leerSoloLetras(const std::string& prompt) {
    return leerConValidacion(prompt, InputHelper::esSoloLetras,
                             "[Error] Dato invalido. Ingrese solo letras y espacios (sin numeros ni signos).");
}

std::string InputHelper::leerSalaVirtual(const std::string& prompt) {
    return leerConValidacion(prompt, InputHelper::esSalaValida,
                             "[Error] Sala invalida. Use solo letras, numeros, espacios o guiones (-) e incluya al menos una letra.");
}

FechaHora InputHelper::leerFechaHora() {
    while (true) {
        std::cout << "\n--- Ingreso de Fecha y Hora ---\n";
        int d = leerEntero("Dia (1-31): ", 1, 31);
        int m = leerEntero("Mes (1-12): ", 1, 12);
        int a = leerEntero("Anio (2026-2030): ", 2026, 2030);
        int h = leerEntero("Hora (0-23): ", 0, 23);
        int min = leerEntero("Minuto (0-59): ", 0, 59);

        if (FechaHora::esValida(d, m, a, h, min)) {
            return FechaHora(d, m, a, h, min);
        } else {
            std::cout << "[Error] La combinacion de fecha y hora no es valida en el calendario. Intente nuevamente.\n";
        }
    }
}

void InputHelper::pausar() {
    std::cout << "\nPresione ENTER para continuar..." << std::flush;
#ifdef _WIN32
    if (_isatty(_fileno(stdin))) {
        while (true) {
            int ch = leerTeclaConsola();
            if (ch == '\r' || ch == '\n') {
                std::cout << "\n";
                return;
            }
        }
    }
#endif
    std::string dummy;
    std::getline(std::cin, dummy);
}

void InputHelper::limpiarPantalla() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

static std::string centrarTexto(const std::string& texto, size_t ancho) {
    if (texto.size() >= ancho) {
        return texto;
    }
    size_t izq = (ancho - texto.size()) / 2;
    size_t der = ancho - texto.size() - izq;
    return std::string(izq, ' ') + texto + std::string(der, ' ');
}

namespace {
#ifdef _WIN32
struct EstadoColorConsola {
    HANDLE handle;
    WORD attrsOriginales;
    bool activo;
};

EstadoColorConsola activarColorTitulo() {
    std::cout << std::flush;
    EstadoColorConsola estado{GetStdHandle(STD_OUTPUT_HANDLE), 7, false};
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    if (estado.handle != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(estado.handle, &csbi)) {
        estado.attrsOriginales = csbi.wAttributes;
        estado.activo = true;
        WORD fondo = estado.attrsOriginales & 0xF0;
        // Cian sobrio (sin estridencias) preservando el color de fondo actual
        SetConsoleTextAttribute(estado.handle, fondo | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    }
    return estado;
}

void restaurarColorTitulo(const EstadoColorConsola& estado) {
    std::cout << std::flush;
    if (estado.activo) {
        SetConsoleTextAttribute(estado.handle, estado.attrsOriginales);
    }
}
#else
struct EstadoColorConsola {};

EstadoColorConsola activarColorTitulo() {
    std::cout << "\033[36m";
    return {};
}

void restaurarColorTitulo(const EstadoColorConsola&) {
    std::cout << "\033[0m";
}
#endif
} // namespace

void InputHelper::imprimirTitulo(const std::string& titulo, const std::string& subtitulo) {
    const std::string linea(44, '=');
    EstadoColorConsola color = activarColorTitulo();

    std::cout << linea << "\n"
              << centrarTexto(titulo, linea.size()) << "\n";
    if (!subtitulo.empty()) {
        std::cout << centrarTexto(subtitulo, linea.size()) << "\n";
    }
    std::cout << linea << "\n";

    restaurarColorTitulo(color);
}

void InputHelper::imprimirMenu(const std::string& titulo,
                               const Lista<std::string>& opciones,
                               const std::string& subtitulo) {
    int anchoContenido = 44;
    if (static_cast<int>(titulo.size()) > anchoContenido) {
        anchoContenido = static_cast<int>(titulo.size());
    }
    if (static_cast<int>(subtitulo.size()) > anchoContenido) {
        anchoContenido = static_cast<int>(subtitulo.size());
    }
    for (int i = 0; i < opciones.getTamanio(); ++i) {
        int largo = static_cast<int>(opciones[i].size());
        if (largo > anchoContenido) {
            anchoContenido = largo;
        }
    }

    const std::string bordeTitulo = "+" + std::string(anchoContenido + 2, '=') + "+";
    const std::string bordeNormal = "+" + std::string(anchoContenido + 2, '-') + "+";

    EstadoColorConsola color = activarColorTitulo();
    std::cout << bordeTitulo << "\n"
              << "| " << centrarTexto(titulo, static_cast<size_t>(anchoContenido)) << " |\n";
    if (!subtitulo.empty()) {
        std::cout << "| " << centrarTexto(subtitulo, static_cast<size_t>(anchoContenido)) << " |\n";
    }
    std::cout << bordeTitulo << "\n";
    restaurarColorTitulo(color);

    for (int i = 0; i < opciones.getTamanio(); ++i) {
        if (opciones.getTamanio() > 1 && i == opciones.getTamanio() - 1) {
            std::cout << bordeNormal << "\n";
        }
        std::cout << "| " << std::left << std::setw(anchoContenido) << opciones[i] << " |\n";
    }
    std::cout << bordeNormal << "\n";
}

void InputHelper::imprimirFicha(std::ostream& os,
                                const std::string& cabecera,
                                const Lista<std::string>& etiquetas,
                                const Lista<std::string>& valores) {
    int cantidad = etiquetas.getTamanio();
    if (valores.getTamanio() < cantidad) {
        cantidad = valores.getTamanio();
    }

    int anchoEtiqueta = 0;
    for (int i = 0; i < cantidad; ++i) {
        int largo = static_cast<int>(etiquetas[i].size());
        if (largo > anchoEtiqueta) {
            anchoEtiqueta = largo;
        }
    }

    int anchoContenido = static_cast<int>(cabecera.size());
    for (int i = 0; i < cantidad; ++i) {
        // Formato de linea: "<etiqueta> : <valor>"
        int largo = anchoEtiqueta + 3 + static_cast<int>(valores[i].size());
        if (largo > anchoContenido) {
            anchoContenido = largo;
        }
    }

    const int anchoMinimo = 42;
    if (anchoContenido < anchoMinimo) {
        anchoContenido = anchoMinimo;
    }

    const std::string borde = "+" + std::string(anchoContenido + 2, '-') + "+";

    os << borde << "\n"
       << "| " << std::left << std::setw(anchoContenido) << cabecera << " |\n"
       << borde << "\n";

    for (int i = 0; i < cantidad; ++i) {
        std::string linea = etiquetas[i]
                          + std::string(anchoEtiqueta - static_cast<int>(etiquetas[i].size()), ' ')
                          + " : " + valores[i];
        os << "| " << std::left << std::setw(anchoContenido) << linea << " |\n";
    }

    os << borde;
}
