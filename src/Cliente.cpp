#include "Cliente.h"

Cliente::Cliente(const std::string& n, const std::string& d)
    : nombre(n), documento(d) {}

std::string Cliente::getNombre() const { return nombre; }
std::string Cliente::getDocumento() const { return documento; }
void Cliente::setNombre(const std::string& n) { nombre = n; }
void Cliente::setDocumento(const std::string& d) { documento = d; }
