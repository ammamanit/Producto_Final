#ifndef CUENTAFINANCIERA_H
#define CUENTAFINANCIERA_H
#include <vector>
#include <memory>
#include <string>
#include "Cliente.h"
#include "Transaccion.h"

class CuentaFinanciera {
private:
    Cliente* titular; // Asociación: la cuenta conoce a su titular, pero no lo posee.
    std::vector<std::unique_ptr<Transaccion> > transacciones; // Composición.
public:
    explicit CuentaFinanciera(Cliente& cliente);
    Cliente& getTitular() const;
    void registrar(std::unique_ptr<Transaccion> t);
    std::size_t cantidad() const;
    Transaccion* buscarPorId(int id) const;
    bool eliminar(int id);
    double totalIngresos() const;
    double totalGastos() const;
    double calcularSaldo() const;
    void ordenarPorMonto();
    const std::vector<std::unique_ptr<Transaccion> >& getTransacciones() const;
};
#endif
