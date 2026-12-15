#ifndef GASTO_H
#define GASTO_H
#include "Transaccion.h"

class Gasto : public Transaccion {
public:
    Gasto(int id, const std::string& fecha, const std::string& categoria,
          double monto, const std::string& descripcion);
    std::string getTipo() const;
    double impactoSaldo() const;
    void mostrar(std::ostream& os) const;
};
#endif
