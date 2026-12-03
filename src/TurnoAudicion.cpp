#include "../include/TurnoAudicion.h"
#include "../include/InputHelper.h"
#include <sstream>

TurnoAudicion::TurnoAudicion()
    : id(0), idMusico(0), idDirector(0), fechaHora(), salaVirtual("Sala-A"), estado("PROGRAMADA") {}

TurnoAudicion::TurnoAudicion(int id, int idMusico, int idDirector, const FechaHora& fechaHora, 
                             const std::string& salaVirtual, const std::string& estado)
    : id(id), idMusico(idMusico), idDirector(idDirector), fechaHora(fechaHora), 
      salaVirtual(salaVirtual), estado(estado) {}

TurnoAudicion::~TurnoAudicion() {}

void TurnoAudicion::cancelar() {
    estado = "CANCELADA";
}

void TurnoAudicion::reprogramar(const FechaHora& nuevaFecha) {
    fechaHora = nuevaFecha;
    estado = "REPROGRAMADA";
}

void TurnoAudicion::finalizar() {
    estado = "FINALIZADA";
}

bool TurnoAudicion::operator==(const TurnoAudicion& otro) const {
    return id == otro.id;
}

std::string TurnoAudicion::toLineaArchivo() const {
    std::ostringstream ss;
    ss << id << ";" 
       << idMusico << ";" 
       << idDirector << ";" 
       << fechaHora.getDia() << ";"
       << fechaHora.getMes() << ";"
       << fechaHora.getAnio() << ";"
       << fechaHora.getHora() << ";"
       << fechaHora.getMinuto() << ";"
       << salaVirtual << ";" 
       << estado;
    return ss.str();
}

TurnoAudicion TurnoAudicion::fromLineaArchivo(const std::string& linea) {
    std::istringstream ss(linea);
    std::string token;

    std::getline(ss, token, ';');
    int id = std::stoi(token);

    std::getline(ss, token, ';');
    int idMusico = std::stoi(token);

    std::getline(ss, token, ';');
    int idDirector = std::stoi(token);

    std::getline(ss, token, ';');
    int dia = std::stoi(token);

    std::getline(ss, token, ';');
    int mes = std::stoi(token);

    std::getline(ss, token, ';');
    int anio = std::stoi(token);

    std::getline(ss, token, ';');
    int hora = std::stoi(token);

    std::getline(ss, token, ';');
    int minuto = std::stoi(token);

    std::string sala;
    std::getline(ss, sala, ';');

    std::string estado;
    std::getline(ss, estado, ';');

    return TurnoAudicion(id, idMusico, idDirector, FechaHora(dia, mes, anio, hora, minuto), sala, estado);
}

std::ostream& operator<<(std::ostream& os, const TurnoAudicion& t) {
    Lista<std::string> etiquetas;
    etiquetas.agregar("Musico ID");
    etiquetas.agregar("Director ID");
    etiquetas.agregar("Fecha y Hora");
    etiquetas.agregar("Sala Virtual");
    etiquetas.agregar("Estado");

    Lista<std::string> valores;
    valores.agregar(std::to_string(t.idMusico));
    valores.agregar(std::to_string(t.idDirector));
    valores.agregar(t.fechaHora.toString());
    valores.agregar(t.salaVirtual);
    valores.agregar(t.estado);

    InputHelper::imprimirFicha(os, "TURNO DE AUDICION - ID #" + std::to_string(t.id), etiquetas, valores);
    return os;
}
