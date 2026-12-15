#ifndef INGRESO_H
#define INGRESO_H
#include "Transaccion.h"

class Ingreso : public Transaccion {
public:
    Ingreso(int id, const std::string& fecha, const std::string& categoria,
            double monto, const std::string& descripcion);
    std::string getTipo() const;
    double impactoSaldo() const;
    void mostrar(std::ostream& os) const;
};
#endif
