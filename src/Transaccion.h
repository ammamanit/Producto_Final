#ifndef TRANSACCION_H
#define TRANSACCION_H
#include <string>
#include <iostream>

// Clase abstracta: define lo común a ingresos y gastos.
class Transaccion {
private:
    int id;
    std::string fecha;
    std::string categoria;
    double monto;
    std::string descripcion;
public:
    Transaccion(int id, const std::string& fecha, const std::string& categoria,
                double monto, const std::string& descripcion);
    virtual ~Transaccion();

    int getId() const;
    std::string getFecha() const;
    std::string getCategoria() const;
    double getMonto() const;
    std::string getDescripcion() const;

    void setFecha(const std::string& valor);
    void setCategoria(const std::string& valor);
    void setMonto(double valor);
    void setDescripcion(const std::string& valor);

    virtual std::string getTipo() const = 0;
    virtual double impactoSaldo() const = 0;
    virtual void mostrar(std::ostream& os) const;

    // Sobrecarga: permite imprimir cualquier transacción con cout << transaccion.
    friend std::ostream& operator<<(std::ostream& os, const Transaccion& t);
};
#endif
