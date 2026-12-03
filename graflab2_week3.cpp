#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <algorithm>
#include <fstream>
#include <chrono>
#include <iomanip>

using namespace std;

struct El {
    int cel;
    int suly;
};

using Graf = vector<vector<El>>;

struct Allapot {
    int aktualis;
    vector<int> utvonal;
    int koltseg;
};

void iranyitottEl(Graf& graf, int honnan, int hova, int suly = 1) {
    graf[honnan].push_back({hova, suly});
}

void iranyitatlanEl(Graf& graf, int a, int b, int suly = 1) {
    graf[a].push_back({b, suly});
    graf[b].push_back({a, suly});
}

void bfsBejaras(const Graf& graf, const vector<string>& nevek, int kezdo) {
    vector<bool> latogatott(graf.size(), false);
    queue<int> sor;

    latogatott[kezdo] = true;
    sor.push(kezdo);

    while (!sor.empty()) {
        int aktualis = sor.front();
        sor.pop();

        cout << nevek[aktualis] << " ";

        for (const El& el : graf[aktualis]) {
            if (!latogatott[el.cel]) {
                latogatott[el.cel] = true;
                sor.push(el.cel);
            }
        }
    }

    cout << '\n';
}

bool szerepel(const vector<int>& utvonal, int csomopont) {
    return find(utvonal.begin(), utvonal.end(), csomopont)
           != utvonal.end();
}

vector<Allapot> bfsUtvonalak(const Graf& graf, int kezdo, int cel) {
    queue<Allapot> sor;
    sor.push({kezdo, {kezdo}, 0});

    vector<Allapot> talalatok;

    while (!sor.empty()) {
        Allapot aktualis = sor.front();
        sor.pop();

        if (aktualis.aktualis == cel) {
            talalatok.push_back(aktualis);
            continue;
        }

        for (const El& el : graf[aktualis.aktualis]) {
            if (!szerepel(aktualis.utvonal, el.cel)) {
                Allapot uj = aktualis;
                uj.aktualis = el.cel;
                uj.utvonal.push_back(el.cel);
                uj.koltseg += el.suly;
                sor.push(uj);
            }
        }
    }

    return talalatok;
}

void kiirUtvonal(const Allapot& allapot, const vector<string>& nevek) {
    for (int i = 0; i < (int)allapot.utvonal.size(); i++) {
        if (i > 0) {
            cout << " -> ";
        }
        cout << nevek[allapot.utvonal[i]];
    }

    cout << " (koltseg: " << allapot.koltseg << ")\n";
}

void kiirOsszesUtvonal(
    const Graf& graf,
    const vector<string>& nevek,
    int kezdo,
    int cel
) {
    vector<Allapot> utak = bfsUtvonalak(graf, kezdo, cel);

    if (utak.empty()) {
        cout << "Nincs utvonal a ket csomopont kozott.\n";
        return;
    }

    cout << "Utvonalak:\n";
    for (const Allapot& ut : utak) {
        kiirUtvonal(ut, nevek);
    }
}

void kiirLegolcsobbEsLegdragabb(
    const Graf& graf,
    const vector<string>& nevek,
    int kezdo,
    int cel
) {
    vector<Allapot> utak = bfsUtvonalak(graf, kezdo, cel);

    if (utak.empty()) {
        cout << "Nincs utvonal a ket csomopont kozott.\n";
        return;
    }

    auto legolcsobb = min_element(
        utak.begin(), utak.end(),
        [](const Allapot& a, const Allapot& b) {
            return a.koltseg < b.koltseg;
        }
    );

    auto legdragabb = max_element(
        utak.begin(), utak.end(),
        [](const Allapot& a, const Allapot& b) {
            return a.koltseg < b.koltseg;
        }
    );

    cout << "Legolcsobb utvonal: ";
    kiirUtvonal(*legolcsobb, nevek);

    cout << "Legdragabb utvonal: ";
    kiirUtvonal(*legdragabb, nevek);
}

void dotFajlKeszit(
    const string& fajlnev,
    const Graf& graf,
    const vector<string>& nevek,
    bool iranyitott
) {
    ofstream fajl(fajlnev);

    if (!fajl) {
        cout << "Nem sikerult letrehozni a fajlt: "
             << fajlnev << '\n';
        return;
    }

    string kapcsolat = iranyitott ? "->" : "--";
    string tipus = iranyitott ? "digraph" : "graph";

    fajl << tipus << " G {\n";

    for (int i = 0; i < (int)graf.size(); i++) {
        for (const El& el : graf[i]) {
            if (iranyitott || i < el.cel) {
                fajl << "  \"" << nevek[i] << "\" "
                     << kapcsolat << " \"" << nevek[el.cel]
                     << "\" [label=\"" << el.suly << "\"];\n";
            }
        }
    }

    fajl << "}\n";
}

int main() {
    // A futásidőmérés kezdete
    auto kezdes = chrono::steady_clock::now();

    vector<string> nevek = {"A", "B", "C", "D"};
    int n = nevek.size();

    // a) Irányítatlan gráf BFS bejárása
    Graf iranyitatlan(n);
    iranyitatlanEl(iranyitatlan, 0, 1);
    iranyitatlanEl(iranyitatlan, 0, 2);
    iranyitatlanEl(iranyitatlan, 1, 3);
    iranyitatlanEl(iranyitatlan, 2, 3);

    cout << "a) BFS bejaras iranyitatlan grafon, A-bol:\n";
    bfsBejaras(iranyitatlan, nevek, 0);

    // b) Irányított gráf BFS bejárása
    Graf iranyitott(n);
    iranyitottEl(iranyitott, 0, 1);
    iranyitottEl(iranyitott, 0, 2);
    iranyitottEl(iranyitott, 1, 3);
    iranyitottEl(iranyitott, 2, 3);

    cout << "\nb) BFS bejaras iranyitott grafon, A-bol:\n";
    bfsBejaras(iranyitott, nevek, 0);

    // c) Minden útvonal az irányított gráfban A-ból D-be
    cout << "\nc) Osszes utvonal iranyitott grafon, A-bol D-be:\n";
    kiirOsszesUtvonal(iranyitott, nevek, 0, 3);

    // d) Súlyozott, irányítatlan gráf
    Graf sulyozottIranyitatlan(n);
    iranyitatlanEl(sulyozottIranyitatlan, 0, 1, 10);
    iranyitatlanEl(sulyozottIranyitatlan, 1, 2, 15);
    iranyitatlanEl(sulyozottIranyitatlan, 0, 2, 40);
    iranyitatlanEl(sulyozottIranyitatlan, 2, 3, 20);
    iranyitatlanEl(sulyozottIranyitatlan, 1, 3, 8);

    cout << "\nd) Legolcsobb es legdragabb utvonal, A-bol C-be:\n";
    kiirLegolcsobbEsLegdragabb(
        sulyozottIranyitatlan, nevek, 0, 2
    );

    // e) Súlyozott, irányított gráf
    Graf sulyozottIranyitott(n);
    iranyitottEl(sulyozottIranyitott, 0, 1, 10);
    iranyitottEl(sulyozottIranyitott, 1, 2, 15);
    iranyitottEl(sulyozottIranyitott, 0, 2, 40);
    iranyitottEl(sulyozottIranyitott, 2, 3, 20);
    iranyitottEl(sulyozottIranyitott, 1, 3, 8);

    cout << "\ne) Legolcsobb es legdragabb utvonal, A-bol D-be:\n";
    kiirLegolcsobbEsLegdragabb(
        sulyozottIranyitott, nevek, 0, 3
    );

    // f) DOT fájlok készítése
    dotFajlKeszit(
        "iranyitatlan.dot",
        sulyozottIranyitatlan,
        nevek,
        false
    );

    dotFajlKeszit(
        "iranyitott.dot",
        sulyozottIranyitott,
        nevek,
        true
    );

    // A futásidőmérés vége
    auto vege = chrono::steady_clock::now();

    double elteltMs =
        chrono::duration<double, milli>(vege - kezdes).count();

    cout << fixed << setprecision(3);
    cout << "\nA program futasi ideje: "
         << elteltMs << " ms\n";

    return 0;
}