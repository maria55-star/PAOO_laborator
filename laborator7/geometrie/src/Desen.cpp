#include "Desen.h"

#include <stdexcept>
#include <utility>

namespace editor {

// namespace fara nume: aceste nume sunt vizibile DOAR in fisierul acesta
namespace {
    const std::size_t CAPACITATE_INITIALA = 2;

    void log(const std::string& mesaj, const std::string& titlu) {
        std::cout << "  [Desen] " << mesaj << " \"" << titlu << "\"\n";
    }
}

// ---------------- functii ajutatoare ----------------

void Desen::elibereaza() {
    for (std::size_t i = 0; i < nr; i++)
        delete forme[i];   // destructor virtual => se apeleaza ~Cerc / ~Dreptunghi / ~Triunghi
    delete[] forme;
    forme = nullptr;
    nr = 0;
    capacitate = 0;
}

void Desen::mareste() {
    std::size_t nouaCapacitate = (capacitate == 0) ? CAPACITATE_INITIALA : capacitate * 2;
    geometrie::Forma** nou = new geometrie::Forma*[nouaCapacitate];
    for (std::size_t i = 0; i < nr; i++)
        nou[i] = forme[i];   // mut doar pointerii, formele raman aceleasi
    delete[] forme;
    forme = nou;
    capacitate = nouaCapacitate;
}

// ---------------- constructor / destructor ----------------

Desen::Desen(const std::string& titlu)
    : titlu(titlu), forme(nullptr), nr(0), capacitate(0) {
    log("constructor", titlu);
}

Desen::~Desen() {
    if (forme == nullptr && titlu.empty())
        std::cout << "  [Desen] destructor (obiect gol, din care s-a facut move)\n";
    else
        log("destructor", titlu);
    elibereaza();
}

// ---------------- copiere ----------------

// copy constructor: copie profunda (fiecare forma este clonata)
Desen::Desen(const Desen& other)
    : titlu(other.titlu), forme(nullptr), nr(0), capacitate(other.nr) {
    log("copy constructor", titlu);
    if (capacitate > 0) {
        forme = new geometrie::Forma*[capacitate];
        for (std::size_t i = 0; i < other.nr; i++) {
            forme[i] = other.forme[i]->clone();   // clone e virtual => se copiaza tipul corect
            nr++;
        }
    }
}

// copy assignment (varianta clasica):
// 1) protectie la a = a, 2) INTAI copiez, 3) APOI eliberez ce aveam, 4) return *this
Desen& Desen::operator=(const Desen& other) {
    log("copy assignment", other.titlu);
    if (this == &other)
        return *this;

    geometrie::Forma** copie = nullptr;
    if (other.nr > 0) {
        copie = new geometrie::Forma*[other.nr];
        for (std::size_t i = 0; i < other.nr; i++)
            copie[i] = other.forme[i]->clone();
    }

    elibereaza();          // abia acum sterg vechile forme
    forme = copie;
    nr = other.nr;
    capacitate = other.nr;
    titlu = other.titlu;
    return *this;          // permite a = b = c
}

// ---------------- mutare ----------------

// move constructor: "fur" pointerul, sursa ramane goala dar valida
Desen::Desen(Desen&& other) noexcept
    : titlu(std::exchange(other.titlu, std::string())),
      forme(std::exchange(other.forme, nullptr)),
      nr(std::exchange(other.nr, 0)),
      capacitate(std::exchange(other.capacitate, 0)) {
    log("move constructor", titlu);
}

// move assignment: eliberez ce am, apoi preiau resursele lui other
Desen& Desen::operator=(Desen&& other) noexcept {
    log("move assignment", other.titlu);
    if (this != &other) {   // a = std::move(a) nu trebuie sa strice obiectul
        elibereaza();
        titlu = std::exchange(other.titlu, std::string());
        forme = std::exchange(other.forme, nullptr);
        nr = std::exchange(other.nr, 0);
        capacitate = std::exchange(other.capacitate, 0);
    }
    return *this;
}

// ---------------- operatori ----------------

Desen& Desen::operator+=(const geometrie::Forma& f) {
    if (nr == capacitate)
        mareste();
    forme[nr] = f.clone();
    nr++;
    return *this;
}

Desen Desen::operator+(const Desen& other) const {
    Desen rezultat(*this);   // copie a desenului din stanga
    rezultat.titlu = titlu + " + " + other.titlu;
    for (std::size_t i = 0; i < other.nr; i++)
        rezultat += *other.forme[i];
    return rezultat;         // fara std::move: ar impiedica NRVO
}

geometrie::Forma& Desen::operator[](std::size_t i) {
    if (i >= nr)
        throw std::out_of_range("index " + std::to_string(i) + " in afara desenului");
    return *forme[i];
}

const geometrie::Forma& Desen::operator[](std::size_t i) const {
    if (i >= nr)
        throw std::out_of_range("index " + std::to_string(i) + " in afara desenului");
    return *forme[i];
}

double Desen::ariaTotala() const {
    double total = 0;
    for (std::size_t i = 0; i < nr; i++)
        total += forme[i]->aria();
    return total;
}

std::ostream& operator<<(std::ostream& os, const Desen& d) {
    os << "Desen \"" << d.titlu << "\" (" << d.nr << " forme)\n";
    for (std::size_t i = 0; i < d.nr; i++) {
        os << "   " << i << ": ";
        d.forme[i]->deseneaza(os);
    }
    return os;
}

} // namespace editor
