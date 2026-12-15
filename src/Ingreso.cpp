#include "Ingreso.h"
Ingreso::Ingreso(int id, const std::string& f, const std::string& c,
                 double m, const std::string& d)
    : Transaccion(id, f, c, m, d) {}
std::string Ingreso::getTipo() const { return "INGRESO"; }
double Ingreso::impactoSaldo() const { return getMonto(); }
void Ingreso::mostrar(std::ostream& os) const {
    Transaccion::mostrar(os);
}
