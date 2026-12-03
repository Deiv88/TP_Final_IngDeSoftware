#include "include/SistemaOrquesta.h"
#include "include/InputHelper.h"
#include "include/Excepciones.h"
#include <iostream>

void subMenuMusicos(SistemaOrquesta& sistema) {
    int opcion = -1;
    while (opcion != 0) {
        InputHelper::limpiarPantalla();
        Lista<std::string> opciones;
        opciones.agregar("1. Registrar Musico");
        opciones.agregar("2. Baja Logica de Musico");
        opciones.agregar("3. Reactivar Musico");
        opciones.agregar("4. Modificar Musico");
        opciones.agregar("5. Buscar Musico por ID");
        opciones.agregar("6. Listar Musicos (Todos)");
        opciones.agregar("7. Listar Musicos (Solo Activos)");
        opciones.agregar("0. Volver al Menu Principal");
        InputHelper::imprimirMenu("GESTION DE MUSICOS / ASPIRANTES", opciones);
        opcion = InputHelper::leerEntero("Seleccione una opcion: ", 0, 7);

        if (opcion != 0) {
            InputHelper::limpiarPantalla();
        }

        try {
            switch (opcion) {
                case 1: {
                    std::cout << "--- Registrar Nuevo Musico ---\n\n";
                    std::string nombre = InputHelper::leerSoloLetras("Nombre y Apellido: ");
                    std::string instrumento = InputHelper::leerSoloLetras("Instrumento: ");
                    std::string nivel = InputHelper::leerSoloLetras("Nivel (Inicial/Intermedio/Avanzado): ");
                    sistema.registrarMusico(nombre, instrumento, nivel);
                    std::cout << "\n[Exito] Musico registrado correctamente en el sistema.\n";
                    break;
                }
                case 2: {
                    std::cout << "--- Baja Logica de Musico ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Musico a dar de baja: ", 1);
                    sistema.bajaLogicaMusico(id);
                    std::cout << "\n[Exito] Baja logica procesada con exito.\n";
                    break;
                }
                case 3: {
                    std::cout << "--- Reactivar Musico ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Musico a reactivar: ", 1);
                    sistema.reactivarMusico(id);
                    std::cout << "\n[Exito] Musico reactivado con exito.\n";
                    break;
                }
                case 4: {
                    std::cout << "--- Modificar Musico ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Musico a modificar: ", 1);
                    Musico actual = sistema.buscarMusico(id);
                    std::cout << "\nDatos actuales:\n" << actual << "\n\n";
                    std::string nombre = InputHelper::leerSoloLetras("Nuevo Nombre y Apellido: ");
                    std::string instrumento = InputHelper::leerSoloLetras("Nuevo Instrumento: ");
                    std::string nivel = InputHelper::leerSoloLetras("Nuevo Nivel: ");
                    sistema.modificarMusico(id, nombre, instrumento, nivel);
                    std::cout << "\n[Exito] Musico modificado correctamente.\n";
                    break;
                }
                case 5: {
                    std::cout << "--- Buscar Musico por ID ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Musico: ", 1);
                    Musico m = sistema.buscarMusico(id);
                    std::cout << "\nResultado:\n" << m << "\n";
                    break;
                }
                case 6:
                    std::cout << "--- Listado Completo de Musicos ---\n\n";
                    sistema.listarMusicos(false);
                    break;
                case 7:
                    std::cout << "--- Listado de Musicos Activos ---\n\n";
                    sistema.listarMusicos(true);
                    break;
            }
        } catch (const ExcepcionOrquesta& e) {
            std::cout << "\n[Error de Sistema] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "\n[Error Inesperado] " << e.what() << "\n";
        }

        if (opcion != 0) {
            InputHelper::pausar();
        }
    }
}

void subMenuDirectores(SistemaOrquesta& sistema) {
    int opcion = -1;
    while (opcion != 0) {
        InputHelper::limpiarPantalla();
        Lista<std::string> opciones;
        opciones.agregar("1. Registrar Director");
        opciones.agregar("2. Eliminar Director");
        opciones.agregar("3. Modificar Director");
        opciones.agregar("4. Buscar Director por ID");
        opciones.agregar("5. Listar Directores");
        opciones.agregar("0. Volver al Menu Principal");
        InputHelper::imprimirMenu("GESTION DE DIRECTORES / EVALUADORES", opciones);
        opcion = InputHelper::leerEntero("Seleccione una opcion: ", 0, 5);

        if (opcion != 0) {
            InputHelper::limpiarPantalla();
        }

        try {
            switch (opcion) {
                case 1: {
                    std::cout << "--- Registrar Nuevo Director ---\n\n";
                    std::string nombre = InputHelper::leerSoloLetras("Nombre y Apellido: ");
                    std::string especialidad = InputHelper::leerSoloLetras("Especialidad/Catedra: ");
                    sistema.registrarDirector(nombre, especialidad);
                    std::cout << "\n[Exito] Director registrado correctamente.\n";
                    break;
                }
                case 2: {
                    std::cout << "--- Eliminar Director ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Director a eliminar: ", 1);
                    sistema.bajaDirector(id);
                    std::cout << "\n[Exito] Director eliminado del sistema.\n";
                    break;
                }
                case 3: {
                    std::cout << "--- Modificar Director ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Director a modificar: ", 1);
                    Director actual = sistema.buscarDirector(id);
                    std::cout << "\nDatos actuales:\n" << actual << "\n\n";
                    std::string nombre = InputHelper::leerSoloLetras("Nuevo Nombre y Apellido: ");
                    std::string especialidad = InputHelper::leerSoloLetras("Nueva Especialidad/Catedra: ");
                    sistema.modificarDirector(id, nombre, especialidad);
                    std::cout << "\n[Exito] Director modificado correctamente.\n";
                    break;
                }
                case 4: {
                    std::cout << "--- Buscar Director por ID ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID de Director: ", 1);
                    Director d = sistema.buscarDirector(id);
                    std::cout << "\nResultado:\n" << d << "\n";
                    break;
                }
                case 5:
                    std::cout << "--- Listado de Directores / Evaluadores ---\n\n";
                    sistema.listarDirectores();
                    break;
            }
        } catch (const ExcepcionOrquesta& e) {
            std::cout << "\n[Error de Sistema] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "\n[Error Inesperado] " << e.what() << "\n";
        }

        if (opcion != 0) {
            InputHelper::pausar();
        }
    }
}

void subMenuTurnos(SistemaOrquesta& sistema) {
    int opcion = -1;
    while (opcion != 0) {
        InputHelper::limpiarPantalla();
        Lista<std::string> opciones;
        opciones.agregar("1. Agendar Nuevo Turno de Audicion");
        opciones.agregar("2. Cancelar Turno");
        opciones.agregar("3. Reprogramar Turno");
        opciones.agregar("4. Buscar Turno por ID");
        opciones.agregar("5. Listar Todos los Turnos");
        opciones.agregar("6. Listar Turnos por Musico");
        opciones.agregar("7. Listar Turnos por Director");
        opciones.agregar("0. Volver al Menu Principal");
        InputHelper::imprimirMenu("GESTION DE TURNOS DE AUDICION", opciones);
        opcion = InputHelper::leerEntero("Seleccione una opcion: ", 0, 7);

        if (opcion != 0) {
            InputHelper::limpiarPantalla();
        }

        try {
            switch (opcion) {
                case 1: {
                    std::cout << "--- Agendar Turno de Audicion ---\n\n";
                    int idMusico = InputHelper::leerEntero("ID del Musico: ", 1);
                    int idDirector = InputHelper::leerEntero("ID del Director/Evaluador: ", 1);
                    FechaHora fecha = InputHelper::leerFechaHora();
                    std::string sala = InputHelper::leerSalaVirtual("Nombre de Sala Virtual (ej. Sala-Violines-1): ");
                    sistema.agendarTurno(idMusico, idDirector, fecha, sala);
                    std::cout << "\n[Exito] Turno de audicion agendado correctamente.\n";
                    break;
                }
                case 2: {
                    std::cout << "--- Cancelar Turno de Audicion ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID del Turno a cancelar: ", 1);
                    sistema.cancelarTurno(id);
                    std::cout << "\n[Exito] Turno cancelado correctamente.\n";
                    break;
                }
                case 3: {
                    std::cout << "--- Reprogramar Turno de Audicion ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID del Turno a reprogramar: ", 1);
                    TurnoAudicion actual = sistema.buscarTurno(id);
                    std::cout << "\nTurno actual:\n" << actual << "\n\n";
                    std::cout << "Ingrese la nueva fecha y horario:\n";
                    FechaHora nuevaFecha = InputHelper::leerFechaHora();
                    sistema.reprogramarTurno(id, nuevaFecha);
                    std::cout << "\n[Exito] Turno reprogramado correctamente.\n";
                    break;
                }
                case 4: {
                    std::cout << "--- Buscar Turno por ID ---\n\n";
                    int id = InputHelper::leerEntero("Ingrese ID del Turno: ", 1);
                    TurnoAudicion t = sistema.buscarTurno(id);
                    std::cout << "\nResultado:\n" << t << "\n";
                    break;
                }
                case 5:
                    std::cout << "--- Listado de Todos los Turnos ---\n\n";
                    sistema.listarTurnos();
                    break;
                case 6: {
                    std::cout << "--- Listar Turnos por Musico ---\n\n";
                    int idMusico = InputHelper::leerEntero("ID del Musico: ", 1);
                    std::cout << "\n";
                    sistema.listarTurnosPorMusico(idMusico);
                    break;
                }
                case 7: {
                    std::cout << "--- Listar Turnos por Director ---\n\n";
                    int idDirector = InputHelper::leerEntero("ID del Director: ", 1);
                    std::cout << "\n";
                    sistema.listarTurnosPorDirector(idDirector);
                    break;
                }
            }
        } catch (const ExcepcionOrquesta& e) {
            std::cout << "\n[Error de Sistema] " << e.what() << "\n";
        } catch (const std::exception& e) {
            std::cout << "\n[Error Inesperado] " << e.what() << "\n";
        }

        if (opcion != 0) {
            InputHelper::pausar();
        }
    }
}

int main() {
    SistemaOrquesta sistema;
    int opcionPrincipal = -1;

    while (opcionPrincipal != 0) {
        InputHelper::limpiarPantalla();
        Lista<std::string> opciones;
        opciones.agregar("1. Administracion de Musicos");
        opciones.agregar("2. Administracion de Directores / Evaluadores");
        opciones.agregar("3. Administracion de Turnos y Audiciones");
        opciones.agregar("0. Salir");
        InputHelper::imprimirMenu("SISTEMA DE TURNOS - ORQUESTA VIRTUAL", opciones, "Ingenieria de Software I");
        opcionPrincipal = InputHelper::leerEntero("Seleccione una opcion: ", 0, 3);

        switch (opcionPrincipal) {
            case 1:
                subMenuMusicos(sistema);
                break;
            case 2:
                subMenuDirectores(sistema);
                break;
            case 3:
                subMenuTurnos(sistema);
                break;
            case 0:
                InputHelper::limpiarPantalla();
                InputHelper::imprimirTitulo("Guardando estado y saliendo del sistema...");
                break;
        }
    }

    return 0;
}
