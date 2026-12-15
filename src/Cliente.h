#ifndef CLIENTE_H
#define CLIENTE_H
#include <string>

class Cliente {
private:
    std::string nombre;
    std::string documento;
public:
    Cliente(const std::string& nombre = "Usuario", const std::string& documento = "00000000");
    std::string getNombre() const;
    std::string getDocumento() const;
    void setNombre(const std::string& nuevoNombre);
    void setDocumento(const std::string& nuevoDocumento);
};
#endif
