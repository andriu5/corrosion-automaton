#include "modelo347.h"
#include <sstream>

const std::map<std::string, std::tuple<int, int, int>> ColorDict = {
    {"GRIS",      std::make_tuple(128, 128, 128)},
    {"CELESTE",   std::make_tuple(135, 206, 250)},
    {"SALMON",    std::make_tuple(250, 128, 114)},
    {"CAFE",      std::make_tuple(139, 69, 19)},
    {"FUXIA",     std::make_tuple(255, 0, 255)},
    {"MORADO",    std::make_tuple(163, 73, 164)},
    {"AZUL",      std::make_tuple(0, 0, 255)},
    {"AMARILLO",  std::make_tuple(255, 255, 0)},
    {"VERDE",     std::make_tuple(0, 255, 0)},
    {"ROJO",      std::make_tuple(255, 0, 0)},
    {"BLANCO",    std::make_tuple(255, 255, 255)}
};

Celula::Celula(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : nombre(nombre), color(color), sitio(sitio), posicion(posicion) {}

std::string Celula::getNombre() const { return nombre; }
void Celula::setNombre(const std::string& nuevo_nombre) { nombre = nuevo_nombre; }
Color Celula::getColor() const { return color; }
void Celula::setColor(Color nuevo_color) { color = nuevo_color; }
std::string Celula::getSitio() const { return sitio; }
void Celula::setSitio(const std::string& nuevo_sitio) { sitio = nuevo_sitio; }
std::vector<int> Celula::getPosicion() const { return posicion; }
void Celula::setPosicion(const std::vector<int>& nueva_posicion) { posicion = nueva_posicion; }

std::string Celula::toString() const {
    std::ostringstream oss;
    oss << "Nombre: " << nombre << "\n"
        << "Color: " << static_cast<int>(color) << "\n"
        << "Sitio: " << sitio << "\n"
        << "Posicion: [";
    for (size_t i = 0; i < posicion.size(); ++i) {
        oss << posicion[i];
        if (i + 1 < posicion.size()) oss << ", ";
    }
    oss << "]";
    return oss.str();
}

Celula* Celula::getInstance() { return this; }

Celula* Celula::operator+(const Celula& other) const {
    std::string new_nombre = nombre + other.nombre;
    Color new_color = color; // Color addition logic can be improved
    std::string new_sitio = sitio + other.sitio;
    std::vector<int> new_posicion = posicion;
    new_posicion.insert(new_posicion.end(), other.posicion.begin(), other.posicion.end());
    return new Celula(new_nombre, new_color, new_sitio, new_posicion);
}

std::map<std::string, std::string> Celula::serialize() const {
    std::map<std::string, std::string> result;
    result["nombre"] = nombre;
    result["sitio"] = sitio;
    // Color and posicion serialization can be improved
    return result;
}

// Derived cell types
SitioFe::SitioFe(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::GRIS, "Fe", posicion) {}
SitioO2::SitioO2(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::CELESTE, "O2", posicion) {}
SitioFeO::SitioFeO(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::SALMON, "FeO", posicion) {}
SitioFe2O3::SitioFe2O3(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::CAFE, "Fe2O3", posicion) {}
SitioRx::SitioRx(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::AZUL, "Reactivo", posicion) {}
SitioCr::SitioCr(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::FUXIA, "Cr", posicion) {}
SitioCr2O3::SitioCr2O3(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::AZUL, "Cr2O3", posicion) {}
SitioNi::SitioNi(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::AMARILLO, "Ni", posicion) {}
SitioNiO::SitioNiO(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::VERDE, "NiO", posicion) {}
SitioCl::SitioCl(const std::string& nombre, Color color, const std::string& sitio, std::vector<int> posicion)
    : Celula(nombre, Color::ROJO, "Cl", posicion) {}
