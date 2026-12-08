#ifndef PUNCT_H
#define PUNCT_H

#include <iostream>

// in header NU folosesc "using namespace std;" (s-ar propaga in toate fisierele care il includ)

namespace geometrie {

// namespace imbricat: constante si functii ajutatoare
namespace util {
    const double PI = 3.14159265358979;
    double rotunjeste(double valoare, int zecimale);
}

// Punct in plan - pentru supraincarcarea operatorilor
// (nu detine resurse, deci operator= generat de compilator e suficient - Rule of Zero)
class Punct {
private:
    double x;
    double y;

public:
    Punct(double x = 0, double y = 0);

    double getX() const { return x; }
    double getY() const { return y; }

    // operatori aritmetici (membri: operandul din stanga este *this)
    Punct operator+(const Punct& p) const;
    Punct operator-(const Punct& p) const;
    Punct operator*(double k) const;
    Punct& operator+=(const Punct& p);   // modifica *this, returneaza referinta
    Punct operator-() const;             // minus unar

    // operatori de comparatie
    bool operator==(const Punct& p) const;
    bool operator!=(const Punct& p) const;   // definit prin ==

    double distanta(const Punct& p) const;

    // in "cout << p" operandul din stanga e ostream, deci operator<< nu poate fi membru
    friend std::ostream& operator<<(std::ostream& os, const Punct& p);
    friend std::istream& operator>>(std::istream& is, Punct& p);
};

// 2 * p: scalarul e in stanga, deci trebuie functie non-membru
Punct operator*(double k, const Punct& p);

} // namespace geometrie

#endif
