#ifndef INPUTHELPER_H
#define INPUTHELPER_H

#include "FechaHora.h"
#include "Lista.h"
#include <iostream>
#include <string>

/**
 * @brief Utilitario para ingreso seguro y blindado por teclado (std::cin).
 * Evita bloqueos y bucles infinitos ante datos no validos.
 */
class InputHelper {
public:
    static int leerEntero(const std::string& prompt, int minVal = -2147483647, int maxVal = 2147483647);
    static std::string leerTextoNoVacio(const std::string& prompt);
    static std::string leerSoloLetras(const std::string& prompt);
    static std::string leerSalaVirtual(const std::string& prompt);
    static bool esSoloLetras(const std::string& texto);
    static bool esSalaValida(const std::string& texto);
    static FechaHora leerFechaHora();
    static void pausar();
    static void limpiarPantalla();
    static void imprimirTitulo(const std::string& titulo, const std::string& subtitulo = "");
    static void imprimirMenu(const std::string& titulo,
                             const Lista<std::string>& opciones,
                             const std::string& subtitulo = "");
    static void imprimirFicha(std::ostream& os,
                              const std::string& cabecera,
                              const Lista<std::string>& etiquetas,
                              const Lista<std::string>& valores);
};

#endif // INPUTHELPER_H
