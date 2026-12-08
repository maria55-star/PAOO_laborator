#ifndef FORME_H
#define FORME_H

#include <iostream>
#include <string>

#include "Punct.h"

// namespace-ul geometrie este "redeschis" aici: e acelasi cu cel din Punct.h
namespace geometrie {

// ============================================================
// Interfete: DOAR functii pur virtuale + destructor virtual
// ============================================================

class IDesenabil {
public:
    virtual ~IDesenabil() = default;
    virtual void deseneaza(std::ostream& os) const = 0;
};

class IMasurabil {
public:
    virtual ~IMasurabil() = default;
    virtual double aria() const = 0;
    virtual double perimetru() const = 0;
};

// ============================================================
// Clasa de baza abstracta: are date membre si functii normale,
// dar si functii pur virtuale => nu se pot crea obiecte Forma
// ============================================================

class Forma : public IDesenabil, public IMasurabil {
protected:
    std::string nume;
    Punct pozitie;

public:
    Forma(const std::string& nume, const Punct& pozitie);
    ~Forma() override;   // virtual (mostenit de la interfete)

    const std::string& getNume() const { return nume; }
    const Punct& getPozitie() const { return pozitie; }

    // virtuala, dar NU pura: are implementare, subclasele o pot suprascrie
    virtual void muta(const Punct& deplasare);

    // pur virtuale proprii
    virtual std::string tip() const = 0;
    virtual Forma* clone() const = 0;   // "constructor de copiere virtual"

    // implementarea din IDesenabil, comuna pentru toate formele
    void deseneaza(std::ostream& os) const override;
};

// ============================================================
// Subclase concrete
// ============================================================

class Cerc : public Forma {
private:
    double raza;

public:
    Cerc(const std::string& nume, const Punct& centru, double raza);
    ~Cerc() override;

    double aria() const override;
    double perimetru() const override;
    std::string tip() const override { return "Cerc"; }
    Forma* clone() const override;
};

class Dreptunghi : public Forma {
private:
    double latime;
    double inaltime;

public:
    Dreptunghi(const std::string& nume, const Punct& coltStangaJos,
               double latime, double inaltime);

    double aria() const override;
    double perimetru() const override;
    std::string tip() const override { return "Dreptunghi"; }
    Forma* clone() const override;
};

class Triunghi : public Forma {
private:
    Punct b;
    Punct c;   // primul varf (a) este pozitia mostenita din Forma

public:
    Triunghi(const std::string& nume, const Punct& a, const Punct& b, const Punct& c);

    double aria() const override;
    double perimetru() const override;
    std::string tip() const override { return "Triunghi"; }
    Forma* clone() const override;

    // la triunghi trebuie mutate toate cele 3 varfuri, nu doar pozitia
    void muta(const Punct& deplasare) override;
};

} // namespace geometrie

#endif
