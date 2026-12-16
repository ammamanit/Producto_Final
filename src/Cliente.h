#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>

class Cliente {
private:
    std::string nombre;
    std::string documento;
    std::string nacionalidad;
    std::string correo;

public:
    Cliente(const std::string& nombre = "Usuario",
            const std::string& documento = "00000000",
            const std::string& nacionalidad = "Peruana",
            const std::string& correo = "");

    std::string getNombre() const;
    std::string getDocumento() const;
    std::string getNacionalidad() const;
    std::string getCorreo() const;

    void setNombre(const std::string& nuevoNombre);
    void setDocumento(const std::string& nuevoDocumento);
    void setNacionalidad(const std::string& nuevaNacionalidad);
    void setCorreo(const std::string& nuevoCorreo);
};

#endif
