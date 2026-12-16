#include "SistemaFinanciero.h"
#include "Ingreso.h"
#include "Gasto.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>
#include <cstdlib>
#include <cerrno>
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#include <sys/types.h>
#endif

using namespace std;

namespace {
    // Crea una carpeta si todavia no existe. Compatible con Windows y Linux.
    void crearCarpeta(const string& nombre) {
#ifdef _WIN32
        if (_mkdir(nombre.c_str()) != 0 && errno != EEXIST) {
#else
        if (mkdir(nombre.c_str(), 0755) != 0 && errno != EEXIST) {
#endif
            cerr << "No se pudo crear la carpeta: " << nombre << "\n";
        }
    }

    string leerTexto(const string& mensaje) {
        string valor;
        cout << mensaje;
        getline(cin, valor);
        return valor;
    }

    double leerMonto(const string& mensaje) {
        double valor;
        while (true) {
            cout << mensaje;
            if (cin >> valor && valor > 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return valor;
            }
            cout << "Monto no valido. Ingrese un numero mayor que cero.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    int leerEntero(const string& mensaje) {
        int valor;
        while (true) {
            cout << mensaje;
            if (cin >> valor) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return valor;
            }
            cout << "Ingrese un numero entero valido.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }
}

SistemaFinanciero::SistemaFinanciero()
    : cliente(), cuenta(cliente),
      archivoDatos("../data/transacciones.txt"),
      archivoReporte("../reportes/reporte_financiero.txt"),
      archivoCliente("../data/cliente.txt"), siguienteId(1) {
    crearCarpeta("../data");
    crearCarpeta("../reportes");
}

void SistemaFinanciero::registrarCliente() {
    cout << "===== DATOS DEL TITULAR =====\n";

    cliente.setNombre(leerTexto("Nombre y apellidos: "));
    cliente.setDocumento(leerTexto("DNI: "));
    cliente.setNacionalidad(leerTexto("Nacionalidad: "));
    cliente.setCorreo(leerTexto("Correo electronico: "));

    guardarCliente();
}

void SistemaFinanciero::guardarCliente() const {
    ofstream archivo(archivoCliente.c_str());

    if (archivo.is_open()) {
        archivo << limpiarCampo(cliente.getNombre()) << "|"
                << limpiarCampo(cliente.getDocumento()) << "|"
                << limpiarCampo(cliente.getNacionalidad()) << "|"
                << limpiarCampo(cliente.getCorreo());
        archivo.close();
        cout << "Datos del titular guardados correctamente.\n";
    }
}

void SistemaFinanciero::cargarCliente() {
    ifstream archivo(archivoCliente.c_str());

    if (!archivo.is_open()) {
        registrarCliente();
        return;
    }

    string linea, nombre, documento, nacionalidad, correo;

    if (getline(archivo, linea)) {
        stringstream datos(linea);

        if (getline(datos, nombre, '|') &&
            getline(datos, documento, '|') &&
            getline(datos, nacionalidad, '|') &&
            getline(datos, correo)) {

            cliente.setNombre(nombre);
            cliente.setDocumento(documento);
            cliente.setNacionalidad(nacionalidad);
            cliente.setCorreo(correo);

            cout << "Bienvenido: " << cliente.getNombre() << "\n";
        } else {
            registrarCliente();
        }
    } else {
        registrarCliente();
    }

    archivo.close();
}

bool SistemaFinanciero::idExiste(int id) const {
    return cuenta.buscarPorId(id) != 0;
}

string SistemaFinanciero::limpiarCampo(const string& texto) {
    string limpio = texto;
    for (size_t i = 0; i < limpio.size(); ++i)
        if (limpio[i] == '|' || limpio[i] == '\n' || limpio[i] == '\r')
            limpio[i] = ' ';
    return limpio;
}

void SistemaFinanciero::cargar() {
    ifstream archivo(archivoDatos.c_str());
    if (!archivo.is_open()) {
        cout << "No existe un archivo previo. Se iniciara un registro nuevo.\n";
        return;
    }

    string linea;
    while (getline(archivo, linea)) {
        stringstream ss(linea);
        string tipo, idTexto, fecha, categoria, montoTexto, descripcion;
        if (!getline(ss, tipo, '|') || !getline(ss, idTexto, '|') ||
            !getline(ss, fecha, '|') || !getline(ss, categoria, '|') ||
            !getline(ss, montoTexto, '|') || !getline(ss, descripcion))
            continue;

        try {
            int id = atoi(idTexto.c_str());
            double monto = atof(montoTexto.c_str());
            if (id <= 0 || monto <= 0 || idExiste(id)) continue;

            if (tipo == "INGRESO")
                cuenta.registrar(unique_ptr<Transaccion>(
                    new Ingreso(id, fecha, categoria, monto, descripcion)));
            else if (tipo == "GASTO")
                cuenta.registrar(unique_ptr<Transaccion>(
                    new Gasto(id, fecha, categoria, monto, descripcion)));

            if (id >= siguienteId) siguienteId = id + 1;
        } catch (...) {
            // Se omite una linea dañada sin interrumpir la carga.
        }
    }
    cout << "Se cargaron " << cuenta.cantidad() << " transacciones.\n";
}

void SistemaFinanciero::guardar() const {
    ofstream archivo(archivoDatos.c_str());
    if (!archivo.is_open()) {
        cout << "No se pudo abrir " << archivoDatos << " para guardar.\n";
        return;
    }
    const vector<unique_ptr<Transaccion> >& lista = cuenta.getTransacciones();
    for (size_t i = 0; i < lista.size(); ++i) {
        const Transaccion& t = *lista[i];
        archivo << t.getTipo() << '|' << t.getId() << '|'
                << limpiarCampo(t.getFecha()) << '|'
                << limpiarCampo(t.getCategoria()) << '|'
                << fixed << setprecision(2) << t.getMonto() << '|'
                << limpiarCampo(t.getDescripcion()) << '\n';
    }
    cout << "Datos guardados correctamente.\n";
}

void SistemaFinanciero::registrarTransaccion() {
    if (cliente.getNombre().empty() || cliente.getDocumento().empty()) {
        cout << "No hay cliente registrado. Ingrese los datos del titular primero:\n";
        registrarCliente();
    }

    cout << "\n1. Ingreso\n2. Gasto\n";
    int tipo = leerEntero("Seleccione el tipo: ");
    if (tipo != 1 && tipo != 2) {
        cout << "Opcion no valida.\n";
        return;
    }
    string fecha = limpiarCampo(leerTexto("Fecha (DD/MM/AAAA): "));
    string categoria = limpiarCampo(leerTexto("Categoria: "));
    double monto = leerMonto("Monto (S/): ");
    string descripcion = limpiarCampo(leerTexto("Descripcion: "));

    unique_ptr<Transaccion> nueva;
    if (tipo == 1)
        nueva.reset(new Ingreso(siguienteId, fecha, categoria, monto, descripcion));
    else
        nueva.reset(new Gasto(siguienteId, fecha, categoria, monto, descripcion));

    cuenta.registrar(std::move(nueva));
    cout << "Transaccion registrada con ID " << siguienteId
         << " para " << cliente.getNombre() << ".\n";
    ++siguienteId;
    guardar();
}

void SistemaFinanciero::listarTransacciones() const {
    const vector<unique_ptr<Transaccion> >& lista = cuenta.getTransacciones();
    if (lista.empty()) {
        cout << "No hay transacciones registradas.\n";
        return;
    }
    cout << "\n--- LISTA DE TRANSACCIONES ---\n";
    for (size_t i = 0; i < lista.size(); ++i)
        cout << *lista[i] << '\n';
}

void SistemaFinanciero::buscarTransaccion() const {
    int id = leerEntero("Ingrese el ID que desea buscar: ");
    Transaccion* t = cuenta.buscarPorId(id);
    if (t) cout << *t << '\n';
    else cout << "No se encontro una transaccion con ese ID.\n";
}

void SistemaFinanciero::modificarTransaccion() {
    int id = leerEntero("ID de la transaccion a modificar: ");
    Transaccion* t = cuenta.buscarPorId(id);
    if (!t) {
        cout << "No se encontro el registro.\n";
        return;
    }
    cout << "Registro actual: " << *t << '\n';
    string fecha = leerTexto("Nueva fecha: ");
    string categoria = leerTexto("Nueva categoria: ");
    double monto = leerMonto("Nuevo monto (S/): ");
    string descripcion = leerTexto("Nueva descripcion: ");

    t->setFecha(limpiarCampo(fecha));
    t->setCategoria(limpiarCampo(categoria));
    t->setMonto(monto);
    t->setDescripcion(limpiarCampo(descripcion));
    guardar();
    cout << "Transaccion actualizada.\n";
}

void SistemaFinanciero::eliminarTransaccion() {
    int id = leerEntero("ID de la transaccion a eliminar: ");
    if (cuenta.eliminar(id)) {
        guardar();
        cout << "Transaccion eliminada.\n";
    } else cout << "No se encontro el registro.\n";
}

void SistemaFinanciero::mostrarResumen() const {
    cout << fixed << setprecision(2);
    cout << "\n--- RESUMEN FINANCIERO ---\n";
    cout << "Titular: " << cuenta.getTitular().getNombre() << '\n';
    cout << "Ingresos: S/ " << cuenta.totalIngresos() << '\n';
    cout << "Gastos:   S/ " << cuenta.totalGastos() << '\n';
    cout << "Saldo:    S/ " << cuenta.calcularSaldo() << '\n';
    cout << "Cantidad de movimientos: " << cuenta.cantidad() << '\n';
}

void SistemaFinanciero::generarReporte() const {
    ofstream reporte(archivoReporte.c_str());
    if (!reporte.is_open()) {
        cout << "No se pudo crear el reporte. Verifique la carpeta reportes.\n";
        return;
    }
    reporte << "========== REPORTE FINANCIERO ==========\n";
    reporte << "Titular: " << cuenta.getTitular().getNombre() << '\n';
    reporte << fixed << setprecision(2);
    reporte << "Total de ingresos: S/ " << cuenta.totalIngresos() << '\n';
    reporte << "Total de gastos: S/ " << cuenta.totalGastos() << '\n';
    reporte << "Saldo disponible: S/ " << cuenta.calcularSaldo() << '\n';
    reporte << "----------------------------------------\n";
    const vector<unique_ptr<Transaccion> >& lista = cuenta.getTransacciones();
    for (size_t i = 0; i < lista.size(); ++i)
        reporte << *lista[i] << '\n';
    reporte << "========================================\n";
    cout << "Reporte generado en " << archivoReporte << ".\n";
}

void SistemaFinanciero::ejecutar() {
    cargarCliente();
    cargar();

    int opcion;
    do {
        cout << "\n========== CONTROL FINANCIERO =========="
             << "\n1. Registrar ingreso o gasto"
             << "\n2. Listar transacciones"
             << "\n3. Buscar transaccion por ID"
             << "\n4. Modificar transaccion"
             << "\n5. Eliminar transaccion"
             << "\n6. Ordenar por monto"
             << "\n7. Mostrar resumen financiero"
             << "\n8. Generar reporte .txt"
             << "\n9. Guardar datos"
             << "\n10. Registrar / cambiar cliente"
             << "\n0. Guardar y salir\n";
        opcion = leerEntero("Seleccione una opcion: ");

        switch (opcion) {
            case 1: registrarTransaccion(); break;
            case 2: listarTransacciones(); break;
            case 3: buscarTransaccion(); break;
            case 4: modificarTransaccion(); break;
            case 5: eliminarTransaccion(); break;
            case 6:
                cuenta.ordenarPorMonto();
                guardar();
                cout << "Transacciones ordenadas por monto ascendente.\n";
                break;
            case 7: mostrarResumen(); break;
            case 8: generarReporte(); break;
            case 9: guardar(); break;
            case 10: registrarCliente(); break;
            case 0: guardar(); cout << "Hasta luego.\n"; break;
            default: cout << "Opcion no valida.\n";
        }
    } while (opcion != 0);
}
