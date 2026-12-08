#include "Forme.h"

#include <cmath>

namespace geometrie {

// ---------------- Forma ----------------

Forma::Forma(const std::string& nume, const Punct& pozitie)
    : nume(nume), pozitie(pozitie) {}

Forma::~Forma() {
    std::cout << "  [~Forma] " << nume << "\n";
}

void Forma::muta(const Punct& deplasare) {
    pozitie += deplasare;
}

void Forma::deseneaza(std::ostream& os) const {
    // tip(), aria() si perimetru() sunt virtuale => se apeleaza versiunea subclasei (dynamic binding)
    os << tip() << " \"" << nume << "\" la " << pozitie
       << " | aria = " << util::rotunjeste(aria(), 2)
       << ", perimetru = " << util::rotunjeste(perimetru(), 2) << "\n";
}

// ---------------- Cerc ----------------

Cerc::Cerc(const std::string& nume, const Punct& centru, double raza)
    : Forma(nume, centru), raza(raza) {}

Cerc::~Cerc() {
    // se vede ordinea: intai ~Cerc, apoi ~Forma
    std::cout << "  [~Cerc] " << nume << "\n";
}

double Cerc::aria() const {
    return util::PI * raza * raza;
}

double Cerc::perimetru() const {
    return 2 * util::PI * raza;
}

Forma* Cerc::clone() const {
    return new Cerc(*this);
}

// ---------------- Dreptunghi ----------------

Dreptunghi::Dreptunghi(const std::string& nume, const Punct& coltStangaJos,
                       double latime, double inaltime)
    : Forma(nume, coltStangaJos), latime(latime), inaltime(inaltime) {}

double Dreptunghi::aria() const {
    return latime * inaltime;
}

double Dreptunghi::perimetru() const {
    return 2 * (latime + inaltime);
}

Forma* Dreptunghi::clone() const {
    return new Dreptunghi(*this);
}

// ---------------- Triunghi ----------------

Triunghi::Triunghi(const std::string& nume, const Punct& a, const Punct& b, const Punct& c)
    : Forma(nume, a), b(b), c(c) {}

double Triunghi::aria() const {
    // |AB x AC| / 2
    Punct ab = b - pozitie;
    Punct ac = c - pozitie;
    return std::fabs(ab.getX() * ac.getY() - ab.getY() * ac.getX()) / 2;
}

double Triunghi::perimetru() const {
    return pozitie.distanta(b) + b.distanta(c) + c.distanta(pozitie);
}

Forma* Triunghi::clone() const {
    return new Triunghi(*this);
}

void Triunghi::muta(const Punct& deplasare) {
    Forma::muta(deplasare);   // apelez si versiunea din baza (muta varful a)
    b += deplasare;
    c += deplasare;
}

} // namespace geometrie
