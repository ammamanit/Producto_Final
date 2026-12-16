#include "Cliente.h"

Cliente::Cliente(const std::string& n, const std::string& d,
                 const std::string& na, const std::string& c)
    : nombre(n), documento(d), nacionalidad(na), correo(c) {}

std::string Cliente::getNombre() const { return nombre; }
std::string Cliente::getDocumento() const { return documento; }
std::string Cliente::getNacionalidad() const { return nacionalidad; }
std::string Cliente::getCorreo() const { return correo; }

void Cliente::setNombre(const std::string& n) { nombre = n; }
void Cliente::setDocumento(const std::string& d) { documento = d; }
void Cliente::setNacionalidad(const std::string& n) { nacionalidad = n; }
void Cliente::setCorreo(const std::string& c) { correo = c; }