#ifndef DESEN_H
#define DESEN_H

#include <cstddef>
#include <iostream>
#include <string>

#include "Forme.h"

// namespace separat pentru partea de "editor", care foloseste geometria
namespace editor {

// Desen = colectie de forme alocate dinamic (vector de pointeri facut de mana).
// Detine memorie => Rule of Five: destructor, copy ctor, copy assignment,
// move ctor, move assignment.
class Desen {
private:
    std::string titlu;
    geometrie::Forma** forme;   // fiecare forma e o copie (clone) detinuta de Desen
    std::size_t nr;
    std::size_t capacitate;

    void elibereaza();
    void mareste();

public:
    explicit Desen(const std::string& titlu = "fara titlu");
    ~Desen();

    Desen(const Desen& other);                  // copy constructor
    Desen& operator=(const Desen& other);       // copy assignment
    Desen(Desen&& other) noexcept;              // move constructor
    Desen& operator=(Desen&& other) noexcept;   // move assignment

    // adauga o copie a formei; returneaza *this ca sa se poata inlantui
    Desen& operator+=(const geometrie::Forma& f);
    // desen nou cu formele din ambele desene
    Desen operator+(const Desen& other) const;

    // acces la forma i, cu verificarea indexului
    geometrie::Forma& operator[](std::size_t i);
    const geometrie::Forma& operator[](std::size_t i) const;

    std::size_t size() const { return nr; }
    const std::string& getTitlu() const { return titlu; }
    void setTitlu(const std::string& t) { titlu = t; }
    double ariaTotala() const;

    friend std::ostream& operator<<(std::ostream& os, const Desen& d);
};

} // namespace editor

#endif
