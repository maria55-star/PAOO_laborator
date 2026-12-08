// Lucrare 7 - PAOO
// 1. supraincarcarea operatorilor (inclusiv copy + move assignment)
// 2. mostenire, functii virtuale, functii pur virtuale, interfete
// 3. namespaces

#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

#include "Desen.h"
#include "Forme.h"
#include "Punct.h"

// alias de namespace
namespace geo = geometrie;

// using declaration: aduc doar numele Punct, nu tot namespace-ul
using geometrie::Punct;
using std::cout;

// functii scrise pentru INTERFETE: nu stiu ce forma primesc
void afiseazaMasuri(const geo::IMasurabil& m) {
    cout << "aria = " << geo::util::rotunjeste(m.aria(), 2)
         << ", perimetrul = " << geo::util::rotunjeste(m.perimetru(), 2) << "\n";
}

void deseneazaToate(const std::vector<const geo::IDesenabil*>& lista) {
    for (const geo::IDesenabil* d : lista)
        d->deseneaza(cout);
}

int main() {
    cout << "===== 1. Operatori pe Punct =====\n";
    {
        Punct a(1, 2), b(4, 6);
        cout << "a = " << a << ", b = " << b << "\n";
        cout << "a + b = " << a + b << "\n";
        cout << "b - a = " << b - a << "\n";
        cout << "a * 3 = " << a * 3 << ", 3 * a = " << 3 * a << "\n";
        cout << "-a = " << -a << "\n";
        a += b;
        cout << "dupa a += b: a = " << a << "\n";
        cout << "a == Punct(5, 8)? " << (a == Punct(5, 8)) << "\n";
        cout << "a != b? " << (a != b) << "\n";
        cout << "distanta(b, origine) = " << b.distanta(Punct()) << "\n";
    }

    cout << "\n===== 2. Mostenire, functii virtuale, interfete =====\n";
    {
        geo::Cerc c("roata", Punct(0, 0), 1);
        geo::Dreptunghi d("usa", Punct(1, 1), 2, 3);
        geo::Triunghi t("acoperis", Punct(0, 0), Punct(4, 0), Punct(0, 3));
        // geo::Forma f("x", Punct());   // EROARE: Forma e abstracta
        // geo::IMasurabil m;            // EROARE: interfata e abstracta

        cout << "-- polimorfism prin pointeri la clasa de baza:\n";
        geo::Forma* forme[] = {&c, &d, &t};
        for (geo::Forma* f : forme)
            f->deseneaza(cout);   // dynamic binding

        cout << "-- prin interfata IMasurabil (referinta):\n";
        afiseazaMasuri(t);

        cout << "-- prin interfata IDesenabil:\n";
        deseneazaToate({&c, &t});

        cout << "-- muta() este virtuala, Triunghi o suprascrie:\n";
        geo::Forma& rf = t;
        rf.muta(Punct(10, 10));
        rf.deseneaza(cout);       // aria nu se schimba, pozitia da

        cout << "-- delete prin pointer la interfata (destructor virtual):\n";
        geo::IMasurabil* p = new geo::Cerc("temporar", Punct(2, 2), 2);
        afiseazaMasuri(*p);
        delete p;                 // se apeleaza ~Cerc, apoi ~Forma
        cout << "-- sfarsit bloc, se distrug c, d, t:\n";
    }

    cout << "\n===== 3. Desen: copy / move constructor si assignment =====\n";
    {
        editor::Desen casa("casa");
        casa += geo::Dreptunghi("perete", Punct(0, 0), 4, 3);
        casa += geo::Triunghi("acoperis", Punct(0, 3), Punct(4, 3), Punct(2, 5));
        cout << casa;

        cout << "-- copy constructor:\n";
        editor::Desen copie(casa);
        copie[0].muta(Punct(100, 0));   // modific doar copia
        cout << "original: " << casa[0].getPozitie()
             << ", copie: " << copie[0].getPozitie() << " (copie profunda)\n";

        cout << "-- copy assignment:\n";
        editor::Desen altul("altul");
        altul += geo::Cerc("soare", Punct(10, 10), 1);
        altul = casa;
        cout << altul;

        cout << "-- atribuire inlantuita a = b = c:\n";
        editor::Desen x("x"), y("y");
        x = y = casa;
        cout << "x are " << x.size() << " forme, y are " << y.size() << " forme\n";

        cout << "-- auto-atribuire:\n";
        casa = casa;
        cout << "casa are inca " << casa.size() << " forme\n";

        cout << "-- move constructor:\n";
        editor::Desen mutat(std::move(copie));
        cout << "mutat: " << mutat.size() << " forme, copie (dupa move): "
             << copie.size() << " forme\n";

        cout << "-- move assignment:\n";
        editor::Desen tinta("tinta");
        tinta += geo::Cerc("vechi", Punct(), 1);
        tinta = std::move(mutat);
        cout << "tinta: " << tinta.size() << " forme, mutat (dupa move): "
             << mutat.size() << " forme\n";

        cout << "-- move assignment dintr-un temporar (operator+):\n";
        editor::Desen gradina("gradina");
        gradina += geo::Cerc("tufis", Punct(8, 0), 1);
        tinta = casa + gradina;   // rezultatul lui + e rvalue => move assignment
        cout << tinta;
        cout << "aria totala = " << geo::util::rotunjeste(tinta.ariaTotala(), 2) << "\n";

        cout << "-- operator[] cu index gresit:\n";
        try {
            tinta[99].deseneaza(cout);
        } catch (const std::out_of_range& e) {
            cout << "Exceptie: " << e.what() << "\n";
        }

        cout << "-- sfarsit bloc, se distrug desenele:\n";
    }

    cout << "\n===== Sfarsit program =====\n";
    return 0;
}
