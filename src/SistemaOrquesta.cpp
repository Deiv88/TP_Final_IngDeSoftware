#include "../include/SistemaOrquesta.h"
#include "../include/GestorArchivos.h"
#include "../include/Excepciones.h"
#include "../include/InputHelper.h"
#include <iostream>
#include <iomanip>

namespace {

void imprimirSeparador(const Lista<int>& anchos) {
    std::cout << "+";
    for (int i = 0; i < anchos.getTamanio(); ++i) {
        std::cout << std::string(anchos[i] + 2, '-') << "+";
    }
    std::cout << "\n";
}

void imprimirFila(const Lista<std::string>& celdas, const Lista<int>& anchos) {
    std::cout << "|";
    for (int i = 0; i < anchos.getTamanio(); ++i) {
        std::string valor = (i < celdas.getTamanio()) ? celdas[i] : "";
        std::cout << " " << std::left << std::setw(anchos[i]) << valor << " |";
    }
    std::cout << "\n";
}

void imprimirTabla(const Lista<std::string>& encabezados, const Lista<Lista<std::string>>& filas) {
    Lista<int> anchos;
    for (int c = 0; c < encabezados.getTamanio(); ++c) {
        int maxAncho = static_cast<int>(encabezados[c].size());
        for (int f = 0; f < filas.getTamanio(); ++f) {
            if (c < filas[f].getTamanio()) {
                int largo = static_cast<int>(filas[f][c].size());
                if (largo > maxAncho) {
                    maxAncho = largo;
                }
            }
        }
        anchos.agregar(maxAncho);
    }

    imprimirSeparador(anchos);
    imprimirFila(encabezados, anchos);
    imprimirSeparador(anchos);
    for (int f = 0; f < filas.getTamanio(); ++f) {
        imprimirFila(filas[f], anchos);
    }
    imprimirSeparador(anchos);
}

void imprimirTablaTurnos(const Lista<TurnoAudicion>& listaTurnos) {
    Lista<std::string> encabezados;
    encabezados.agregar("ID");
    encabezados.agregar("Mus. ID");
    encabezados.agregar("Dir. ID");
    encabezados.agregar("Fecha y Hora");
    encabezados.agregar("Sala Virtual");
    encabezados.agregar("Estado");

    Lista<Lista<std::string>> filas;
    for (int i = 0; i < listaTurnos.getTamanio(); ++i) {
        const TurnoAudicion& t = listaTurnos[i];
        Lista<std::string> fila;
        fila.agregar(std::to_string(t.getId()));
        fila.agregar(std::to_string(t.getIdMusico()));
        fila.agregar(std::to_string(t.getIdDirector()));
        fila.agregar(t.getFechaHora().toString());
        fila.agregar(t.getSalaVirtual());
        fila.agregar(t.getEstado());
        filas.agregar(fila);
    }

    imprimirTabla(encabezados, filas);
}

} // namespace

SistemaOrquesta::SistemaOrquesta(const std::string& rutaM,
                                 const std::string& rutaD,
                                 const std::string& rutaT)
    : rutaMusicos(rutaM), rutaDirectores(rutaD), rutaTurnos(rutaT),
      proximoIdMusico(1), proximoIdDirector(1), proximoIdTurno(1) {
    cargarDatos();
}

SistemaOrquesta::~SistemaOrquesta() {
    guardarDatos();
}

void SistemaOrquesta::actualizarProximosIds() {
    int maxM = 0;
    for (int i = 0; i < musicos.getTamanio(); ++i) {
        if (musicos[i].getId() > maxM) maxM = musicos[i].getId();
    }
    proximoIdMusico = maxM + 1;

    int maxD = 0;
    for (int i = 0; i < directores.getTamanio(); ++i) {
        if (directores[i].getId() > maxD) maxD = directores[i].getId();
    }
    proximoIdDirector = maxD + 1;

    int maxT = 0;
    for (int i = 0; i < turnos.getTamanio(); ++i) {
        if (turnos[i].getId() > maxT) maxT = turnos[i].getId();
    }
    proximoIdTurno = maxT + 1;
}

void SistemaOrquesta::cargarDatos() {
    GestorArchivos<Musico>::cargar(rutaMusicos, musicos);
    GestorArchivos<Director>::cargar(rutaDirectores, directores);
    GestorArchivos<TurnoAudicion>::cargar(rutaTurnos, turnos);
    actualizarProximosIds();
}

void SistemaOrquesta::guardarDatos() {
    GestorArchivos<Musico>::guardar(rutaMusicos, musicos);
    GestorArchivos<Director>::guardar(rutaDirectores, directores);
    GestorArchivos<TurnoAudicion>::guardar(rutaTurnos, turnos);
}

int SistemaOrquesta::obtenerIndiceMusico(int id) const {
    for (int i = 0; i < musicos.getTamanio(); ++i) {
        if (musicos[i].getId() == id) return i;
    }
    return -1;
}

int SistemaOrquesta::obtenerIndiceDirector(int id) const {
    for (int i = 0; i < directores.getTamanio(); ++i) {
        if (directores[i].getId() == id) return i;
    }
    return -1;
}

int SistemaOrquesta::obtenerIndiceTurno(int id) const {
    for (int i = 0; i < turnos.getTamanio(); ++i) {
        if (turnos[i].getId() == id) return i;
    }
    return -1;
}

// ==================== ABML MÚSICOS ====================

void SistemaOrquesta::registrarMusico(const std::string& nombre, const std::string& instrumento, const std::string& nivel) {
    if (!InputHelper::esSoloLetras(nombre) || !InputHelper::esSoloLetras(instrumento) || !InputHelper::esSoloLetras(nivel)) {
        throw DatoInvalidoException("Nombre, instrumento y nivel deben contener solo letras y espacios.");
    }
    Musico nuevo(proximoIdMusico++, nombre, instrumento, nivel, true);
    musicos.agregar(nuevo);
    guardarDatos();
}

void SistemaOrquesta::bajaLogicaMusico(int id) {
    int idx = obtenerIndiceMusico(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe musico con ID " + std::to_string(id));
    }
    musicos[idx].darDeBaja();
    guardarDatos();
}

void SistemaOrquesta::reactivarMusico(int id) {
    int idx = obtenerIndiceMusico(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe musico con ID " + std::to_string(id));
    }
    musicos[idx].reactivar();
    guardarDatos();
}

void SistemaOrquesta::modificarMusico(int id, const std::string& nuevoNombre, const std::string& nuevoInst, const std::string& nuevoNivel) {
    if (!InputHelper::esSoloLetras(nuevoNombre) || !InputHelper::esSoloLetras(nuevoInst) || !InputHelper::esSoloLetras(nuevoNivel)) {
        throw DatoInvalidoException("Nombre, instrumento y nivel deben contener solo letras y espacios.");
    }
    int idx = obtenerIndiceMusico(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe musico con ID " + std::to_string(id));
    }
    musicos[idx].setNombre(nuevoNombre);
    musicos[idx].setInstrumento(nuevoInst);
    musicos[idx].setNivel(nuevoNivel);
    guardarDatos();
}

Musico SistemaOrquesta::buscarMusico(int id) const {
    int idx = obtenerIndiceMusico(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe musico con ID " + std::to_string(id));
    }
    return musicos[idx];
}

void SistemaOrquesta::listarMusicos(bool soloActivos) const {
    if (musicos.estaVacia()) {
        std::cout << "No hay musicos registrados en el sistema.\n";
        return;
    }

    Lista<std::string> encabezados;
    encabezados.agregar("ID");
    encabezados.agregar("Nombre");
    encabezados.agregar("Instrumento");
    encabezados.agregar("Nivel");
    encabezados.agregar("Estado");

    Lista<Lista<std::string>> filas;
    for (int i = 0; i < musicos.getTamanio(); ++i) {
        if (!soloActivos || musicos[i].isActivo()) {
            Lista<std::string> fila;
            fila.agregar(std::to_string(musicos[i].getId()));
            fila.agregar(musicos[i].getNombre());
            fila.agregar(musicos[i].getInstrumento());
            fila.agregar(musicos[i].getNivel());
            fila.agregar(musicos[i].isActivo() ? "Activo" : "Baja Logica");
            filas.agregar(fila);
        }
    }

    if (filas.estaVacia()) {
        std::cout << "No se encontraron musicos con el criterio solicitado.\n";
        return;
    }

    imprimirTabla(encabezados, filas);
}

// ==================== ABML DIRECTORES ====================

void SistemaOrquesta::registrarDirector(const std::string& nombre, const std::string& especialidad) {
    if (!InputHelper::esSoloLetras(nombre) || !InputHelper::esSoloLetras(especialidad)) {
        throw DatoInvalidoException("Nombre y especialidad deben contener solo letras y espacios.");
    }
    Director nuevo(proximoIdDirector++, nombre, especialidad);
    directores.agregar(nuevo);
    guardarDatos();
}

void SistemaOrquesta::bajaDirector(int id) {
    int idx = obtenerIndiceDirector(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe director con ID " + std::to_string(id));
    }
    // Verificamos si tiene turnos activos asociados
    for (int i = 0; i < turnos.getTamanio(); ++i) {
        if (turnos[i].getIdDirector() == id && turnos[i].getEstado() == "PROGRAMADA") {
            throw ReglaNegocioException("No se puede eliminar el director: tiene turnos activos pendientes.");
        }
    }
    directores.eliminar(idx);
    guardarDatos();
}

void SistemaOrquesta::modificarDirector(int id, const std::string& nuevoNombre, const std::string& nuevaEsp) {
    if (!InputHelper::esSoloLetras(nuevoNombre) || !InputHelper::esSoloLetras(nuevaEsp)) {
        throw DatoInvalidoException("Nombre y especialidad deben contener solo letras y espacios.");
    }
    int idx = obtenerIndiceDirector(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe director con ID " + std::to_string(id));
    }
    directores[idx].setNombre(nuevoNombre);
    directores[idx].setEspecialidad(nuevaEsp);
    guardarDatos();
}

Director SistemaOrquesta::buscarDirector(int id) const {
    int idx = obtenerIndiceDirector(id);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe director con ID " + std::to_string(id));
    }
    return directores[idx];
}

void SistemaOrquesta::listarDirectores() const {
    if (directores.estaVacia()) {
        std::cout << "No hay directores registrados en el sistema.\n";
        return;
    }

    Lista<std::string> encabezados;
    encabezados.agregar("ID");
    encabezados.agregar("Nombre");
    encabezados.agregar("Especialidad / Catedra");

    Lista<Lista<std::string>> filas;
    for (int i = 0; i < directores.getTamanio(); ++i) {
        Lista<std::string> fila;
        fila.agregar(std::to_string(directores[i].getId()));
        fila.agregar(directores[i].getNombre());
        fila.agregar(directores[i].getEspecialidad());
        filas.agregar(fila);
    }

    imprimirTabla(encabezados, filas);
}

// ==================== TURNOS Y REGLAS DE NEGOCIO ====================

void SistemaOrquesta::agendarTurno(int idMusico, int idDirector, const FechaHora& fechaHora, const std::string& sala) {
    if (!InputHelper::esSalaValida(sala)) {
        throw DatoInvalidoException("El nombre de la sala contiene caracteres no permitidos.");
    }
    // 1. Verificacion de existencia y estado del Musico
    int idxM = obtenerIndiceMusico(idMusico);
    if (idxM == -1) {
        throw EntidadNoEncontradaException("El musico ID " + std::to_string(idMusico) + " no existe.");
    }
    if (!musicos[idxM].isActivo()) {
        throw ReglaNegocioException("El musico tiene baja logica. No puede agendar audiciones.");
    }

    // 2. Verificacion de existencia del Director
    int idxD = obtenerIndiceDirector(idDirector);
    if (idxD == -1) {
        throw EntidadNoEncontradaException("El director ID " + std::to_string(idDirector) + " no existe.");
    }

    // 3. Reglas de colision de horarios
    for (int i = 0; i < turnos.getTamanio(); ++i) {
        const TurnoAudicion& t = turnos[i];
        if (t.getEstado() != "CANCELADA") {
            if (t.getIdMusico() == idMusico && t.getFechaHora() == fechaHora) {
                throw TurnoOcupadoException("El musico ya tiene una audicion programada en esa fecha y hora.");
            }
            if (t.getIdDirector() == idDirector && t.getFechaHora() == fechaHora) {
                throw TurnoOcupadoException("El director ya tiene una audicion asignada en esa fecha y hora.");
            }
        }
    }

    TurnoAudicion nuevo(proximoIdTurno++, idMusico, idDirector, fechaHora, sala, "PROGRAMADA");
    turnos.agregar(nuevo);
    guardarDatos();
}

void SistemaOrquesta::cancelarTurno(int idTurno) {
    int idx = obtenerIndiceTurno(idTurno);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe turno con ID " + std::to_string(idTurno));
    }
    if (turnos[idx].getEstado() == "CANCELADA") {
        throw ReglaNegocioException("El turno ya se encuentra cancelado.");
    }
    turnos[idx].cancelar();
    guardarDatos();
}

void SistemaOrquesta::reprogramarTurno(int idTurno, const FechaHora& nuevaFecha) {
    int idx = obtenerIndiceTurno(idTurno);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe turno con ID " + std::to_string(idTurno));
    }
    if (turnos[idx].getEstado() == "CANCELADA") {
        throw ReglaNegocioException("No se puede reprogramar un turno cancelado. Agende un nuevo turno.");
    }

    int idM = turnos[idx].getIdMusico();
    int idD = turnos[idx].getIdDirector();

    for (int i = 0; i < turnos.getTamanio(); ++i) {
        if (i == idx) continue;
        const TurnoAudicion& t = turnos[i];
        if (t.getEstado() != "CANCELADA") {
            if (t.getIdMusico() == idM && t.getFechaHora() == nuevaFecha) {
                throw TurnoOcupadoException("El musico ya tiene una audicion asignada en el nuevo horario solicitado.");
            }
            if (t.getIdDirector() == idD && t.getFechaHora() == nuevaFecha) {
                throw TurnoOcupadoException("El director ya tiene una audicion asignada en el nuevo horario solicitado.");
            }
        }
    }

    turnos[idx].reprogramar(nuevaFecha);
    guardarDatos();
}

TurnoAudicion SistemaOrquesta::buscarTurno(int idTurno) const {
    int idx = obtenerIndiceTurno(idTurno);
    if (idx == -1) {
        throw EntidadNoEncontradaException("No existe turno con ID " + std::to_string(idTurno));
    }
    return turnos[idx];
}

void SistemaOrquesta::listarTurnos() const {
    if (turnos.estaVacia()) {
        std::cout << "No hay turnos registrados en el sistema.\n";
        return;
    }
    imprimirTablaTurnos(turnos);
}

void SistemaOrquesta::listarTurnosPorMusico(int idMusico) const {
    Lista<TurnoAudicion> filtrados;
    for (int i = 0; i < turnos.getTamanio(); ++i) {
        if (turnos[i].getIdMusico() == idMusico) {
            filtrados.agregar(turnos[i]);
        }
    }
    if (filtrados.estaVacia()) {
        std::cout << "No se encontraron turnos para el musico con ID " << idMusico << ".\n";
        return;
    }
    imprimirTablaTurnos(filtrados);
}

void SistemaOrquesta::listarTurnosPorDirector(int idDirector) const {
    Lista<TurnoAudicion> filtrados;
    for (int i = 0; i < turnos.getTamanio(); ++i) {
        if (turnos[i].getIdDirector() == idDirector) {
            filtrados.agregar(turnos[i]);
        }
    }
    if (filtrados.estaVacia()) {
        std::cout << "No se encontraron turnos para el director con ID " << idDirector << ".\n";
        return;
    }
    imprimirTablaTurnos(filtrados);
}
