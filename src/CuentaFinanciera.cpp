#include "CuentaFinanciera.h"
#include <algorithm>

CuentaFinanciera::CuentaFinanciera(Cliente& c) : titular(&c) {}
Cliente& CuentaFinanciera::getTitular() const { return *titular; }

void CuentaFinanciera::registrar(std::unique_ptr<Transaccion> t) {
    transacciones.push_back(std::move(t));
}
std::size_t CuentaFinanciera::cantidad() const { return transacciones.size(); }

Transaccion* CuentaFinanciera::buscarPorId(int id) const {
    for (std::size_t i = 0; i < transacciones.size(); ++i)
        if (transacciones[i]->getId() == id) return transacciones[i].get();
    return 0;
}

bool CuentaFinanciera::eliminar(int id) {
    for (std::vector<std::unique_ptr<Transaccion> >::iterator it = transacciones.begin();
         it != transacciones.end(); ++it) {
        if ((*it)->getId() == id) {
            transacciones.erase(it);
            return true;
        }
    }
    return false;
}

double CuentaFinanciera::totalIngresos() const {
    double total = 0;
    for (std::size_t i = 0; i < transacciones.size(); ++i)
        if (transacciones[i]->getTipo() == "INGRESO") total += transacciones[i]->getMonto();
    return total;
}
double CuentaFinanciera::totalGastos() const {
    double total = 0;
    for (std::size_t i = 0; i < transacciones.size(); ++i)
        if (transacciones[i]->getTipo() == "GASTO") total += transacciones[i]->getMonto();
    return total;
}
double CuentaFinanciera::calcularSaldo() const {
    double saldo = 0;
    for (std::size_t i = 0; i < transacciones.size(); ++i)
        saldo += transacciones[i]->impactoSaldo(); // Polimorfismo.
    return saldo;
}
void CuentaFinanciera::ordenarPorMonto() {
    std::sort(transacciones.begin(), transacciones.end(),
        [](const std::unique_ptr<Transaccion>& a, const std::unique_ptr<Transaccion>& b) {
            return a->getMonto() < b->getMonto();
        });
}
const std::vector<std::unique_ptr<Transaccion> >& CuentaFinanciera::getTransacciones() const {
    return transacciones;
}
