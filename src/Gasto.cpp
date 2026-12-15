#include "Gasto.h"
Gasto::Gasto(int id, const std::string& f, const std::string& c,
             double m, const std::string& d)
    : Transaccion(id, f, c, m, d) {}
std::string Gasto::getTipo() const { return "GASTO"; }
double Gasto::impactoSaldo() const { return -getMonto(); }
void Gasto::mostrar(std::ostream& os) const {
    Transaccion::mostrar(os);
}
