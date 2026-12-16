#ifndef SISTEMAFINANCIERO_H
#define SISTEMAFINANCIERO_H
#include <string>
#include "Cliente.h"
#include "CuentaFinanciera.h"

class SistemaFinanciero {
private:
    Cliente cliente;
    CuentaFinanciera cuenta;
    std::string archivoDatos;
    std::string archivoReporte;
    std::string archivoCliente;
    int siguienteId;
    void cargarCliente();
    void guardarCliente() const;
    void registrarCliente();

    bool idExiste(int id) const;
    static std::string limpiarCampo(const std::string& texto);
public:
    SistemaFinanciero();
    void cargar();
    void guardar() const;
    void registrarTransaccion();
    void listarTransacciones() const;
    void buscarTransaccion() const;
    void modificarTransaccion();
    void eliminarTransaccion();
    void mostrarResumen() const;
    void generarReporte() const;
    void ejecutar();
};
#endif
