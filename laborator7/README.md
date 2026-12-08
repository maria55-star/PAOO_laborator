# Tema 7 - PAOO

Proiect realizat pentru Lucrarea 7 de la laboratorul de PAOO: supraincarcarea operatorilor, mostenire si functii virtuale, namespaces.

## Structura proiectului

```
laborator7/
├── CMakeLists.txt            # proiectul principal: add_subdirectory pentru biblioteca si aplicatie
├── geometrie/                # biblioteca statica "geometrie"
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── Punct.h           # clasa Punct + operatori, namespace geometrie::util
│   │   ├── Forme.h           # interfete, clasa abstracta Forma, Cerc, Dreptunghi, Triunghi
│   │   └── Desen.h           # clasa Desen (Rule of Five), namespace editor
│   └── src/
│       ├── Punct.cpp
│       ├── Forme.cpp
│       └── Desen.cpp
└── app/
    ├── CMakeLists.txt        # executabilul laborator7, link cu geometrie
    └── main.cpp              # aplicatia demonstrativa
```

## 1. Supraincarcarea operatorilor

### Clasa `Punct`

* Operatori membri: `+`, `-`, `*` (cu un scalar), `+=`, `-` unar, `==`, `!=`.
* `operator!=` este scris folosind `==`, ca sa nu poata da rezultate contradictorii.
* `operator<<` si `operator>>` sunt functii `friend`, non-membre. In `cout << p` operandul din stanga este `ostream`, iar noi nu putem adauga membri in `ostream`.
* `3 * a` are nevoie de o functie non-membru `operator*(double, const Punct&)`, pentru ca la un operator membru operandul din stanga trebuie sa fie obiectul clasei.
* `Punct` nu detine resurse (are doar doua `double`), deci `operator=` generat de compilator este corect (Rule of Zero).

### Clasa `Desen`: copy si move assignment

`Desen` tine un vector de pointeri `Forma**` alocat dinamic, iar fiecare forma este o copie facuta cu `clone()`. Pentru ca detine memorie, are nevoie de toate cele 5 functii speciale (Rule of Five):

```cpp
~Desen();
Desen(const Desen& other);                  // copy constructor
Desen& operator=(const Desen& other);       // copy assignment
Desen(Desen&& other) noexcept;              // move constructor
Desen& operator=(Desen&& other) noexcept;   // move assignment
```

**Copy assignment** este varianta clasica:

1. `if (this == &other) return *this;` (protectie la `a = a`)
2. intai se copiaza formele lui `other` (`clone()` pentru fiecare)
3. abia apoi se sterg formele vechi
4. `return *this;` permite `x = y = casa;`

Daca `new` arunca exceptie la pasul 2, obiectul ramane neschimbat, pentru ca nu am sters inca nimic.

Copierea este **profunda**: in `main`, o modificare facuta in copie nu se vede in original.

**Move constructor si move assignment** nu copiaza nimic. Preiau pointerul cu `std::exchange` si lasa sursa goala, dar valida (`nullptr`, `0` forme), ca destructorul ei sa poata rula fara probleme. Ambele sunt `noexcept`. Move assignment-ul are si el protectie la `a = std::move(a)`.

```cpp
tinta = std::move(mutat);     // move assignment (rvalue obtinut cu std::move)
tinta = casa + gradina;       // rezultatul lui + este temporar => tot move assignment
```

Alti operatori ai clasei `Desen`:

* `+=` adauga o copie a unei forme si returneaza `Desen&`, ca sa se poata inlantui.
* `+` creeaza un desen nou din doua desene.
* `[]` are doua versiuni, `const` si non-`const`. Returneaza referinta si arunca `std::out_of_range` la un index gresit.
* `<<` afiseaza tot desenul.

## 2. Mostenire, functii virtuale, functii pur virtuale, interfete

```
   IDesenabil      IMasurabil        <- interfete (doar functii pur virtuale)
         \            /
          \          /
            Forma                    <- clasa abstracta
          /   |    \
      Cerc Dreptunghi Triunghi       <- 3 subclase concrete
```

* **Interfete**: `IDesenabil` (`deseneaza`) si `IMasurabil` (`aria`, `perimetru`) au doar functii pur virtuale si un destructor virtual (`= default`).
* **Clasa abstracta** `Forma`: mosteneste ambele interfete (mostenire multipla) si are date membre (`nume`, `pozitie`), dar declara si functii pur virtuale proprii (`tip()`, `clone()`). Din acest motiv nu se pot crea obiecte `Forma`.
* **Functie virtuala (nepura)**: `muta()` are o implementare in `Forma`, iar `Triunghi` o suprascrie, pentru ca trebuie sa mute toate cele trei varfuri. In versiunea suprascrisa se apeleaza si `Forma::muta()`.
* **Subclase**: `Cerc`, `Dreptunghi` si `Triunghi` implementeaza functiile pur virtuale. Toate suprascrierile sunt marcate cu `override`.
* **Dynamic binding**: `Forma::deseneaza()` apeleaza `tip()`, `aria()` si `perimetru()`, care sunt virtuale, deci se executa versiunea subclasei reale.
* **Destructor virtual**: in `main` se face `delete` printr-un pointer `IMasurabil*`, iar in output apar `~Cerc` si apoi `~Forma`. Fara destructor virtual, `~Cerc` nu s-ar apela.
* **`clone()`** este un "constructor de copiere virtual". `Desen` il foloseste ca sa copieze formele fara sa stie ce tip au.

## 3. Namespaces

* `geometrie`: `Punct`, interfetele si formele. Namespace-ul este **redeschis** in mai multe fisiere (`Punct.h`, `Forme.h`).
* `geometrie::util`: **namespace imbricat** cu `PI` si `rotunjeste()`.
* `editor`: clasa `Desen`, separata de partea de geometrie.
* **namespace fara nume** in `Desen.cpp`: constanta `CAPACITATE_INITIALA` si functia `log` sunt vizibile doar in acel fisier.
* In `main.cpp`:
  * **alias**: `namespace geo = geometrie;`
  * **using declaration**: `using geometrie::Punct;` aduce doar numele `Punct`, nu tot namespace-ul.
  * **nume calificate**: `editor::Desen`, `geo::util::rotunjeste`.
* In headere nu este folosit `using namespace std;`, pentru ca s-ar propaga in toate fisierele care le includ.

## CMake

* `laborator7/CMakeLists.txt` seteaza standardul C++17 si adauga cele doua subdirectoare.
* `geometrie/CMakeLists.txt` creeaza biblioteca statica `geometrie`. Folderul `include` este `PUBLIC`, deci cine face link cu biblioteca il primeste automat.
* `app/CMakeLists.txt` creeaza executabilul `laborator7` si face `target_link_libraries(... geometrie)`.
* Warning-urile sunt activate (`-Wall -Wextra`, respectiv `/W4` pe MSVC).

## Cum se ruleaza

```bash
cd laborator7
mkdir build
cd build
cmake ..
cmake --build .
./app/laborator7
```

Mesajele afisate de `Desen` (`copy constructor`, `move assignment` etc.) si de destructori arata ce functie speciala se apeleaza si cand.

Am verificat si cu `valgrind --leak-check=full`: nu exista memory leaks.
