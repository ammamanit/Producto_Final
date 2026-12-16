# Sistema de Control Financiero Personal

Aplicacion de consola en C++ para registrar y administrar ingresos y gastos personales. Calcula el saldo, permite consultar, modificar, eliminar y ordenar movimientos, conserva los datos entre ejecuciones y genera un reporte de texto.

## Requisitos
- Compilador compatible con C++11 (Dev-C++, Code::Blocks, g++ u otro).
- Ejecutar el programa desde la carpeta principal del proyecto para que encuentre `data/` y `reportes/`.

## Compilar con g++
Desde la carpeta `Sistema_Financiero`:

```bash
g++ -std=c++11 src/main.cpp src/Cliente.cpp src/Transaccion.cpp src/Ingreso.cpp src/Gasto.cpp src/CuentaFinanciera.cpp src/SistemaFinanciero.cpp -o SistemaFinanciero
```

En Windows, ejecutar `SistemaFinanciero.exe`.

En Dev-C++: crear un proyecto de consola, agregar todos los archivos `.cpp` de `src/` y configurar el estándar C++11 si la versión lo permite.

- `data/transacciones.txt`: almacenamiento secuencial de movimientos.
- `reportes/reporte_financiero.txt`: reporte generado por el programa.
- `src/`: cabeceras e implementaciones C++.
- https://docs.google.com/presentation/d/15OSvXzz3ljYOAOifM8_ychwx-tF34RXtsjPD_kdPLYE/edit?slide=id.g1f87997393_0_787#slide=id.g1f87997393_0_787: Documento de presentacion
- 
## Funcionalidades
1. Registrar ingresos y gastos.
2. Listar movimientos.
3. Buscar por ID.
4. Modificar y eliminar movimientos.
5. Ordenar por monto.
6. Consultar ingresos, gastos y saldo.
7. Guardar y recuperar datos.
8. Generar reporte `.txt`.

## Aplicación de POO
- **Encapsulamiento:** atributos privados y métodos públicos.
- **Abstracción:** `Transaccion` es una clase abstracta.
- **Herencia:** `Ingreso` y `Gasto` derivan de `Transaccion`.
- **Polimorfismo:** `impactoSaldo()` se ejecuta mediante punteros a `Transaccion`; cada tipo calcula su efecto de manera distinta.
- **Composición:** `CuentaFinanciera` contiene y administra las transacciones.
- **Asociación:** `CuentaFinanciera` mantiene una referencia al objeto `Cliente`, que existe independientemente.
- **Sobrecarga:** `operator<<` permite mostrar cualquier transacción usando `cout << *transaccion`.

## Formato del archivo de datos
Cada línea representa un movimiento:
`TIPO|ID|FECHA|CATEGORIA|MONTO|DESCRIPCION`

El archivo se organiza secuencialmente y se lee al iniciar el programa.
