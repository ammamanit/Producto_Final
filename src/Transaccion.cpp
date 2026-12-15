#include "Transaccion.h"
#include <iomanip>

Transaccion::Transaccion(int i, const std::string& f, const std::string& c,
                         double m, const std::string& d)
    : id(i), fecha(f), categoria(c), monto(m), descripcion(d) {}

Transaccion::~Transaccion() {}

int Transaccion::getId() const { return id; }
std::string Transaccion::getFecha() const { return fecha; }
std::string Transaccion::getCategoria() const { return categoria; }
double Transaccion::getMonto() const { return monto; }
std::string Transaccion::getDescripcion() const { return descripcion; }

void Transaccion::setFecha(const std::string& v) { fecha = v; }
void Transaccion::setCategoria(const std::string& v) { categoria = v; }
void Transaccion::setMonto(double v) { monto = v; }
void Transaccion::setDescripcion(const std::string& v) { descripcion = v; }

void Transaccion::mostrar(std::ostream& os) const {
    os << std::fixed << std::setprecision(2)
       << "ID: " << id << " | Tipo: " << getTipo()
       << " | Fecha: " << fecha << " | Categoria: " << categoria
       << " | Monto: S/ " << monto << " | Descripcion: " << descripcion;
}

std::ostream& operator<<(std::ostream& os, const Transaccion& t) {
    t.mostrar(os);
    return os;
}
