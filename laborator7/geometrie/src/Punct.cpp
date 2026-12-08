#include "Punct.h"

#include <cmath>

namespace geometrie {

double util::rotunjeste(double valoare, int zecimale) {
    double factor = std::pow(10.0, zecimale);
    return std::round(valoare * factor) / factor;
}

Punct::Punct(double x, double y) : x(x), y(y) {}

Punct Punct::operator+(const Punct& p) const {
    return Punct(x + p.x, y + p.y);
}

Punct Punct::operator-(const Punct& p) const {
    return Punct(x - p.x, y - p.y);
}

Punct Punct::operator*(double k) const {
    return Punct(x * k, y * k);
}

Punct& Punct::operator+=(const Punct& p) {
    x += p.x;
    y += p.y;
    return *this;
}

Punct Punct::operator-() const {
    return Punct(-x, -y);
}

bool Punct::operator==(const Punct& p) const {
    // lucrez cu double, deci compar cu o toleranta
    const double eps = 1e-9;
    return std::fabs(x - p.x) < eps && std::fabs(y - p.y) < eps;
}

bool Punct::operator!=(const Punct& p) const {
    return !(*this == p);
}

double Punct::distanta(const Punct& p) const {
    return std::sqrt((x - p.x) * (x - p.x) + (y - p.y) * (y - p.y));
}

std::ostream& operator<<(std::ostream& os, const Punct& p) {
    os << "(" << p.x << ", " << p.y << ")";
    return os;   // returnez stream-ul ca sa mearga cout << a << b
}

std::istream& operator>>(std::istream& is, Punct& p) {
    is >> p.x >> p.y;
    return is;
}

Punct operator*(double k, const Punct& p) {
    return p * k;   // refolosesc operatorul membru
}

} // namespace geometrie
