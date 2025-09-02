#ifndef MODELO347_H
#define MODELO347_H

#include <string>
#include <map>
#include <vector>
#include <tuple>

// Color dictionary (as RGB tuples)
extern const std::map<std::string, std::tuple<int, int, int>> ColorDict;

// Enum for colors
enum class Color {
    BLANCO,
    NEGRO,
    AMARILLO,
    ROJO,
    GRIS,
    SALMON,
    AZUL,
    FUXIA,
    CELESTE,
    ROSA,
    MORADO,
    VERDE,
    CAFE,
    GRISCLARO
};

class Celula {
public:
    Celula(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
    virtual ~Celula() = default;

    std::string getNombre() const;
    void setNombre(const std::string& nuevo_nombre);

    Color getColor() const;
    void setColor(Color nuevo_color);

    std::string getSitio() const;
    void setSitio(const std::string& nuevo_sitio);

    std::vector<int> getPosicion() const;
    void setPosicion(const std::vector<int>& nueva_posicion);

    virtual std::string toString() const;
    virtual Celula* getInstance();

    virtual Celula* operator+(const Celula& other) const;
    virtual std::map<std::string, std::string> serialize() const;

protected:
    std::string nombre;
    Color color;
    std::string sitio;
    std::vector<int> posicion;
};

// Derived cell types
class SitioFe : public Celula {
public:
    SitioFe(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioO2 : public Celula {
public:
    SitioO2(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioFeO : public Celula {
public:
    SitioFeO(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioFe2O3 : public Celula {
public:
    SitioFe2O3(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioRx : public Celula {
public:
    SitioRx(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioCr : public Celula {
public:
    SitioCr(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioCr2O3 : public Celula {
public:
    SitioCr2O3(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioNi : public Celula {
public:
    SitioNi(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioNiO : public Celula {
public:
    SitioNiO(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};
class SitioCl : public Celula {
public:
    SitioCl(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion);
};

#endif // MODELO347_H
