#include "../include/Director.h"
#include "../include/InputHelper.h"
#include <sstream>

Director::Director() : id(0), nombre(""), especialidad("") {}

Director::Director(int id, const std::string& nombre, const std::string& especialidad)
    : id(id), nombre(nombre), especialidad(especialidad) {}

Director::~Director() {}

bool Director::operator==(const Director& otro) const {
    return id == otro.id;
}

std::string Director::toLineaArchivo() const {
    std::ostringstream ss;
    ss << id << ";" << nombre << ";" << especialidad;
    return ss.str();
}

Director Director::fromLineaArchivo(const std::string& linea) {
    std::istringstream ss(linea);
    std::string token;

    std::getline(ss, token, ';');
    int id = std::stoi(token);

    std::string nombre;
    std::getline(ss, nombre, ';');

    std::string especialidad;
    std::getline(ss, especialidad, ';');

    return Director(id, nombre, especialidad);
}

std::ostream& operator<<(std::ostream& os, const Director& d) {
    Lista<std::string> etiquetas;
    etiquetas.agregar("Nombre");
    etiquetas.agregar("Especialidad");

    Lista<std::string> valores;
    valores.agregar(d.nombre);
    valores.agregar(d.especialidad);

    InputHelper::imprimirFicha(os, "DIRECTOR - ID #" + std::to_string(d.id), etiquetas, valores);
    return os;
}
