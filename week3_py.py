from dataclasses import dataclass
from collections import deque
import time


@dataclass
class El:
    cel: int
    suly: int


@dataclass
class Allapot:
    aktualis: int
    utvonal: list
    koltseg: int


def iranyitott_el(graf, honnan, hova, suly=1):
    """Él hozzáadása irányított gráfhoz."""
    graf[honnan].append(El(hova, suly))


def iranyitatlan_el(graf, a, b, suly=1):
    """Él hozzáadása irányítatlan gráfhoz."""
    graf[a].append(El(b, suly))
    graf[b].append(El(a, suly))


def bfs_bejaras(graf, nevek, kezdo):
    """BFS bejárás a kezdőpontból."""
    latogatott = [False] * len(graf)
    sor = deque([kezdo])
    latogatott[kezdo] = True

    while sor:
        aktualis = sor.popleft()
        print(nevek[aktualis], end=" ")

        for el in graf[aktualis]:
            if not latogatott[el.cel]:
                latogatott[el.cel] = True
                sor.append(el.cel)

    print()


def bfs_utvonalak(graf, kezdo, cel):
    """
    BFS-sel megkeresi az összes olyan útvonalat,
    amelyben egy csomópont sem ismétlődik.
    """
    sor = deque([Allapot(kezdo, [kezdo], 0)])
    talalatok = []

    while sor:
        aktualis = sor.popleft()

        if aktualis.aktualis == cel:
            talalatok.append(aktualis)
            continue

        for el in graf[aktualis.aktualis]:
            if el.cel not in aktualis.utvonal:
                uj_utvonal = aktualis.utvonal + [el.cel]
                uj_koltseg = aktualis.koltseg + el.suly

                sor.append(
                    Allapot(el.cel, uj_utvonal, uj_koltseg)
                )

    return talalatok


def kiir_utvonal(allapot, nevek):
    ut = " -> ".join(nevek[i] for i in allapot.utvonal)
    print(f"{ut} (költség: {allapot.koltseg})")


def kiir_osszes_utvonal(graf, nevek, kezdo, cel):
    utak = bfs_utvonalak(graf, kezdo, cel)

    if not utak:
        print("Nincs útvonal a két csomópont között.")
        return

    print("Útvonalak:")
    for ut in utak:
        kiir_utvonal(ut, nevek)


def kiir_legolcsobb_es_legdragabb(graf, nevek, kezdo, cel):
    utak = bfs_utvonalak(graf, kezdo, cel)

    if not utak:
        print("Nincs útvonal a két csomópont között.")
        return

    legolcsobb = min(utak, key=lambda ut: ut.koltseg)
    legdragabb = max(utak, key=lambda ut: ut.koltseg)

    print("Legolcsóbb útvonal:", end=" ")
    kiir_utvonal(legolcsobb, nevek)

    print("Legdrágább útvonal:", end=" ")
    kiir_utvonal(legdragabb, nevek)


def dot_fajl_keszit(fajlnev, graf, nevek, iranyitott):
    """Graphviz DOT fájlt készít a gráfról."""
    kapcsolat = "->" if iranyitott else "--"
    tipus = "digraph" if iranyitott else "graph"

    with open(fajlnev, "w", encoding="utf-8") as fajl:
        fajl.write(f"{tipus} G {{\n")

        for i, elek in enumerate(graf):
            for el in elek:
                # Irányítatlan élt csak egyszer írunk ki.
                if iranyitott or i < el.cel:
                    fajl.write(
                        f'  "{nevek[i]}" {kapcsolat} "{nevek[el.cel]}" '
                        f'[label="{el.suly}"];\n'
                    )

        fajl.write("}\n")

    print(f"Elkészült a vizualizáció fájlja: {fajlnev}")


def main():
    # Az időmérés kezdete
    kezdes = time.perf_counter()

    nevek = ["A", "B", "C", "D"]
    n = len(nevek)

    # a) Irányítatlan gráf BFS bejárása
    iranyitatlan = [[] for _ in range(n)]
    iranyitatlan_el(iranyitatlan, 0, 1)
    iranyitatlan_el(iranyitatlan, 0, 2)
    iranyitatlan_el(iranyitatlan, 1, 3)
    iranyitatlan_el(iranyitatlan, 2, 3)

    print("a) BFS bejárás irányítatlan gráfon, A-ból:")
    bfs_bejaras(iranyitatlan, nevek, 0)

    # b) Irányított gráf BFS bejárása
    iranyitott = [[] for _ in range(n)]
    iranyitott_el(iranyitott, 0, 1)
    iranyitott_el(iranyitott, 0, 2)
    iranyitott_el(iranyitott, 1, 3)
    iranyitott_el(iranyitott, 2, 3)

    print("\nb) BFS bejárás irányított gráfon, A-ból:")
    bfs_bejaras(iranyitott, nevek, 0)

    # c) Összes útvonal az irányított gráfban A-ból D-be
    print("\nc) Összes útvonal irányított gráfon, A-ból D-be:")
    kiir_osszes_utvonal(iranyitott, nevek, 0, 3)

    # d) Súlyozott, irányítatlan gráf
    sulyozott_iranyitatlan = [[] for _ in range(n)]
    iranyitatlan_el(sulyozott_iranyitatlan, 0, 1, 10)  # A -- B: 10
    iranyitatlan_el(sulyozott_iranyitatlan, 1, 2, 15)  # B -- C: 15
    iranyitatlan_el(sulyozott_iranyitatlan, 0, 2, 40)  # A -- C: 40
    iranyitatlan_el(sulyozott_iranyitatlan, 2, 3, 20)  # C -- D: 20
    iranyitatlan_el(sulyozott_iranyitatlan, 1, 3, 8)   # B -- D: 8

    print("\nd) Legolcsóbb és legdrágább útvonal irányítatlan gráfon, A-ból C-be:")
    kiir_legolcsobb_es_legdragabb(
        sulyozott_iranyitatlan, nevek, 0, 2
    )

    # e) Súlyozott, irányított gráf
    sulyozott_iranyitott = [[] for _ in range(n)]
    iranyitott_el(sulyozott_iranyitott, 0, 1, 10)  # A -> B: 10
    iranyitott_el(sulyozott_iranyitott, 1, 2, 15)  # B -> C: 15
    iranyitott_el(sulyozott_iranyitott, 0, 2, 40)  # A -> C: 40
    iranyitott_el(sulyozott_iranyitott, 2, 3, 20)  # C -> D: 20
    iranyitott_el(sulyozott_iranyitott, 1, 3, 8)   # B -> D: 8

    print("\ne) Legolcsóbb és legdrágább útvonal irányított gráfon, A-ból D-be:")
    kiir_legolcsobb_es_legdragabb(
        sulyozott_iranyitott, nevek, 0, 3
    )

    # f) Gráfok vizualizációjához DOT fájlok készítése
    dot_fajl_keszit(
        "iranyitatlan.dot",
        sulyozott_iranyitatlan,
        nevek,
        iranyitott=False
    )

    dot_fajl_keszit(
        "iranyitott.dot",
        sulyozott_iranyitott,
        nevek,
        iranyitott=True
    )

    # Az időmérés vége
    vege = time.perf_counter()
    eltelt_ms = (vege - kezdes) * 1000

    print(f"\nA program futási ideje: {eltelt_ms:.3f} ms")


if __name__ == "__main__":
    main()

