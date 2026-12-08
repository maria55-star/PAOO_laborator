# Tema 7 - PAOO

Proiect realizat pentru Lucrarea 7 de la laboratorul de PAOO.

## Ce contine aplicatia

Am facut o mica aplicatie cu forme geometrice (cerc, dreptunghi, triunghi) si un „desen" care tine mai multe forme. Cu ea am demonstrat cele 3 subiecte cerute:

1. **Supraincarcarea operatorilor**: clasele `Punct` si `Desen`, inclusiv copy si move assignment.
2. **Mostenire, functii virtuale, functii pur virtuale, interfete**: `Forma` si cele 3 subclase ale ei.
3. **Namespaces**: `geometrie`, `geometrie::util` si `editor`.

## Cum am organizat fisierele

```
laborator7/
├── CMakeLists.txt        -> proiectul principal
├── geometrie/            -> biblioteca cu clasele
│   ├── CMakeLists.txt
│   ├── include/          -> Punct.h, Forme.h, Desen.h
│   └── src/              -> Punct.cpp, Forme.cpp, Desen.cpp
└── app/
    ├── CMakeLists.txt
    └── main.cpp          -> aici se testeaza tot
```

Am separat clasele (biblioteca `geometrie`) de `main`, ca sa fie mai ordonat si ca sa folosesc mai multe `CMakeLists.txt`.

## 1. Supraincarcarea operatorilor

### Punct

Pentru `Punct` am facut operatorii care au sens pentru un punct in plan:

```cpp
Punct a(1, 2), b(4, 6);
a + b;      // (5, 8)
b - a;      // (3, 4)
a * 3;      // (3, 6)
3 * a;      // (3, 6)
-a;         // (-1, -2)
a += b;     // a devine (5, 8)
a == b;     // false
cout << a;  // afiseaza (5, 8)
```

Cateva lucruri pe care le-am retinut:

* `operator<<` nu poate fi membru, pentru ca in `cout << a` in stanga este `cout`, nu un `Punct`. De aceea e functie `friend`.
* La fel si `3 * a`: in stanga e un numar, deci am nevoie de o functie separata, in afara clasei.
* `!=` l-am scris folosind `==`, ca sa nu le scriu de doua ori.
* La `Punct` nu am scris `operator=`, pentru ca nu are pointeri. Cel generat de compilator e suficient.

### Desen (copy + move assignment)

`Desen` tine formele intr-un vector alocat cu `new`. Fiindca are memorie alocata dinamic, are nevoie de toate cele 5 functii speciale (Rule of Five):

```cpp
~Desen();                                   // destructor
Desen(const Desen& other);                  // copy constructor
Desen& operator=(const Desen& other);       // copy assignment
Desen(Desen&& other) noexcept;              // move constructor
Desen& operator=(Desen&& other) noexcept;   // move assignment
```

**Copy assignment** (`a = b`) face o copie profunda:

1. verific daca nu e `a = a`
2. **intai** copiez formele lui `b`
3. **apoi** sterg formele vechi ale lui `a`
4. `return *this`, ca sa mearga si `x = y = z`

Am copiat inainte sa sterg ca, daca `new` da eroare, obiectul sa ramana cum era.

**Move assignment** (`a = std::move(b)`) nu copiaza nimic, doar „fura" pointerul de la `b`. Dupa mutare, `b` ramane gol (0 forme), dar se poate distruge fara probleme.

In `main` se vede cand se apeleaza fiecare:

```cpp
Desen copie(casa);          // copy constructor
altul = casa;               // copy assignment
Desen mutat(std::move(x));  // move constructor
tinta = std::move(mutat);   // move assignment
tinta = casa + gradina;     // tot move assignment, pentru ca rezultatul lui + e temporar
```

Alti operatori de la `Desen`: `+=` (adauga o forma), `+` (uneste doua desene), `[]` (forma de pe pozitia i, arunca exceptie daca indexul e gresit) si `<<` (afiseaza desenul).

## 2. Mostenire si functii virtuale

Ierarhia de clase:

```
 IDesenabil   IMasurabil     <- interfete
       \         /
         Forma               <- clasa abstracta
       /   |    \
   Cerc Dreptunghi Triunghi
```

* **Interfete**: `IDesenabil` si `IMasurabil` au doar functii pur virtuale (`= 0`). Ele spun doar *ce* trebuie sa stie sa faca o clasa, nu *cum*.
* **Clasa abstracta** `Forma`: are si date (nume, pozitie), dar si functii pur virtuale. De aceea nu pot scrie `Forma f;`, ci doar `Cerc`, `Dreptunghi` sau `Triunghi`.
* **Subclasele** implementeaza `aria()`, `perimetru()` etc. Am pus `override` la toate, ca sa ma anunte compilatorul daca gresesc semnatura.
* **Functie virtuala care nu e pura**: `muta()` are deja implementare in `Forma`, dar `Triunghi` o rescrie, pentru ca trebuie mutate toate cele 3 varfuri.
* **Polimorfism**: daca am un `Forma*` care arata spre un `Cerc`, se apeleaza `aria()` de la `Cerc`, nu de la `Forma`.
* **Destructor virtual**: cand fac `delete` printr-un pointer la clasa de baza, se apeleaza intai `~Cerc`, apoi `~Forma` (se vede in output). Fara `virtual` s-ar apela doar `~Forma`.
* `clone()` imi da o copie a formei, fara sa stiu ce tip e. O folosesc in `Desen` cand copiez formele.

## 3. Namespaces

* `geometrie`: aici sunt `Punct` si formele.
* `geometrie::util`: un namespace in alt namespace, cu `PI` si o functie de rotunjire.
* `editor`: aici e clasa `Desen`.
* In `Desen.cpp` am un namespace **fara nume**, pentru functii folosite doar in fisierul acela.
* In `main.cpp`:
  * `namespace geo = geometrie;` este un alias, ca sa scriu mai scurt.
  * `using geometrie::Punct;` aduce doar `Punct`, nu tot namespace-ul.
* In fisierele `.h` nu am pus `using namespace std;`, pentru ca s-ar „lipi" de orice fisier care le include.

## CMake

* `CMakeLists.txt` din `laborator7` seteaza C++17 si include cele doua foldere cu `add_subdirectory`.
* `geometrie/CMakeLists.txt` face o biblioteca (`add_library`) din fisierele `.cpp`.
* `app/CMakeLists.txt` face executabilul si il leaga de biblioteca (`target_link_libraries`).

## Cum se ruleaza

```bash
cd laborator7
mkdir build
cd build
cmake ..
cmake --build .
./app/laborator7
```

Mesajele din output (`copy constructor`, `move assignment`, destructorii) arata ce functie se apeleaza si cand. Am verificat si cu valgrind: nu exista memory leaks.
