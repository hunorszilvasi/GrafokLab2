#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>

using namespace std;

struct Szin {
    string nev;
    int ar;
    string hex; // A Graphviz ábrához használt színkód
};

struct Eredmeny {
    bool vanErvenyes = false;
    int minimumAr = numeric_limits<int>::max();
    int maximumAr = numeric_limits<int>::min();
    vector<int> legolcsobb;
    vector<int> legdragabb;
    long long ervenyesSzinezesek = 0;
};

// Ellenőrzi, hogy két szomszédos ország azonos színt kapott-e.
bool ervenyes(const vector<vector<int>>& graf,
              const vector<int>& szinezes,
              int orszag) {
    for (int szomszed : graf[orszag]) {
        if (szinezes[orszag] == szinezes[szomszed]) {
            return false;
        }
    }
    return true;
}

int szinezesAra(const vector<int>& szinezes,
                const vector<Szin>& szinek) {
    int osszeg = 0;

    for (int szinIndex : szinezes) {
        osszeg += szinek[szinIndex].ar;
    }

    return osszeg;
}

void eredmenytFrissit(Eredmeny& eredmeny,
                      const vector<int>& szinezes,
                      const vector<Szin>& szinek) {
    int ar = szinezesAra(szinezes, szinek);

    eredmeny.ervenyesSzinezesek++;

    if (!eredmeny.vanErvenyes || ar < eredmeny.minimumAr) {
        eredmeny.minimumAr = ar;
        eredmeny.legolcsobb = szinezes;
    }

    if (!eredmeny.vanErvenyes || ar > eredmeny.maximumAr) {
        eredmeny.maximumAr = ar;
        eredmeny.legdragabb = szinezes;
    }

    eredmeny.vanErvenyes = true;
}

// c), d) Rekurzív megoldás.
// Országonként kipróbálja az összes színt, és csak érvényes
// részleges színezés esetén lép tovább.
void rekurzivKereses(int orszag,
                     const vector<vector<int>>& graf,
                     const vector<Szin>& szinek,
                     vector<int>& szinezes,
                     Eredmeny& eredmeny) {
    int n = graf.size();
    int k = szinek.size();

    if (orszag == n) {
        eredmenytFrissit(eredmeny, szinezes, szinek);
        return;
    }

    for (int szin = 0; szin < k; szin++) {
        szinezes[orszag] = szin;

        if (ervenyes(graf, szinezes, orszag)) {
            rekurzivKereses(
                orszag + 1, graf, szinek, szinezes, eredmeny
            );
        }

        szinezes[orszag] = -1;
    }
}

Eredmeny rekurzivMegoldas(const vector<vector<int>>& graf,
                          const vector<Szin>& szinek) {
    vector<int> szinezes(graf.size(), -1);
    Eredmeny eredmeny;

    rekurzivKereses(0, graf, szinek, szinezes, eredmeny);
    return eredmeny;
}

// a), c), d) Iteratív megoldás.
// Az összes lehetséges színkombinációt számlálóként vizsgálja.
// Minden kombináció után ellenőrzi a szomszédsági szabályt.
Eredmeny iterativMegoldas(const vector<vector<int>>& graf,
                          const vector<Szin>& szinek) {
    int n = graf.size();
    int k = szinek.size();

    vector<int> szinezes(n, 0);
    Eredmeny eredmeny;
    bool vanKovetkezo = true;

    while (vanKovetkezo) {
        bool jo = true;

        for (int orszag = 0; orszag < n && jo; orszag++) {
            if (!ervenyes(graf, szinezes, orszag)) {
                jo = false;
            }
        }

        if (jo) {
            eredmenytFrissit(eredmeny, szinezes, szinek);
        }

        // Következő színkombináció előállítása k alapú számlálóként.
        int pozicio = n - 1;

        while (pozicio >= 0 && szinezes[pozicio] == k - 1) {
            szinezes[pozicio] = 0;
            pozicio--;
        }

        if (pozicio < 0) {
            vanKovetkezo = false;
        } else {
            szinezes[pozicio]++;
        }
    }

    return eredmeny;
}

void kiirSzinezes(const string& cim,
                  const vector<int>& szinezes,
                  const vector<string>& orszagNevek,
                  const vector<Szin>& szinek,
                  int ar) {
    cout << cim << " (osszar: " << ar << ")\n";

    for (int i = 0; i < (int)szinezes.size(); i++) {
        cout << "  " << orszagNevek[i] << ": "
             << szinek[szinezes[i]].nev << '\n';
    }
}

void kiirEredmeny(const string& modszer,
                  const Eredmeny& eredmeny,
                  const vector<string>& orszagNevek,
                  const vector<Szin>& szinek) {
    cout << "\n" << modszer << '\n';

    if (!eredmeny.vanErvenyes) {
        cout << "Nincs ervenyes szinezes.\n";
        return;
    }

    cout << "Ervenyes szinezesek szama: "
         << eredmeny.ervenyesSzinezesek << "\n";

    kiirSzinezes(
        "Legolcsobb szinezes",
        eredmeny.legolcsobb,
        orszagNevek,
        szinek,
        eredmeny.minimumAr
    );

    kiirSzinezes(
        "Legdragabb szinezes",
        eredmeny.legdragabb,
        orszagNevek,
        szinek,
        eredmeny.maximumAr
    );
}

// e) DOT fájl készítése a legolcsóbb színezésről.
// A DOT fájl Graphviz programmal jeleníthető meg.
void dotFajlKeszit(const string& fajlnev,
                   const vector<vector<int>>& graf,
                   const vector<string>& orszagNevek,
                   const vector<Szin>& szinek,
                   const vector<int>& szinezes) {
    ofstream fajl(fajlnev);

    if (!fajl) {
        cout << "Nem sikerult letrehozni: " << fajlnev << '\n';
        return;
    }

    fajl << "graph Terkep {\n";
    fajl << "  node [style=filled];\n";

    for (int i = 0; i < (int)graf.size(); i++) {
        fajl << "  \"" << orszagNevek[i]
             << "\" [fillcolor=\"" << szinek[szinezes[i]].hex
             << "\", label=\"" << orszagNevek[i]
             << "\\n" << szinek[szinezes[i]].nev << "\"];\n";
    }

    for (int i = 0; i < (int)graf.size(); i++) {
        for (int szomszed : graf[i]) {
            if (i < szomszed) {
                fajl << "  \"" << orszagNevek[i] << "\" -- \""
                     << orszagNevek[szomszed] << "\";\n";
            }
        }
    }

    fajl << "}\n";
    fajl.close();

    cout << "\nElkeszult a vizualizacio: " << fajlnev << '\n';
}

int main() {
    // a) 4 országos irányítatlan gráf.
    // Az élek a szomszédos országokat jelölik.
    vector<string> orszagNevek = {"A", "B", "C", "D"};
    int n = orszagNevek.size();

    vector<vector<int>> graf(n);

    auto elHozzaad = [&](int a, int b) {
        graf[a].push_back(b);
        graf[b].push_back(a);
    };

    elHozzaad(0, 1); // A szomszédos B-vel
    elHozzaad(0, 2); // A szomszédos C-vel
    elHozzaad(1, 2); // B szomszédos C-vel
    elHozzaad(1, 3); // B szomszédos D-vel
    elHozzaad(2, 3); // C szomszédos D-vel

    // b) Öt szín, mindegyikhez ár és megjelenítési szín.
    vector<Szin> szinek = {
        {"Feher",  10, "#FFFFFF"},
        {"Fekete", 20, "#555555"},
        {"Piros",  30, "#F08080"},
        {"Zold",   40, "#90EE90"},
        {"Kek",    50, "#87CEFA"}
    };

    cout << "Orszagok: " << n << ", szinek: "
         << szinek.size() << "\n";

    // d) Mindkét módszer megoldja a színezést.
    Eredmeny iterativ = iterativMegoldas(graf, szinek);
    Eredmeny rekurziv = rekurzivMegoldas(graf, szinek);

    kiirEredmeny("Iterativ megoldas:", iterativ,
                 orszagNevek, szinek);
    kiirEredmeny("Rekurziv megoldas:", rekurziv,
                 orszagNevek, szinek);

    // e) A legolcsóbb színezés vizualizációja.
    if (iterativ.vanErvenyes) {
        dotFajlKeszit(
            "terkep.dot",
            graf,
            orszagNevek,
            szinek,
            iterativ.legolcsobb
        );
    }

    return 0;
}