package com.mycompany.week3graphs;
import java.io.FileWriter;
import java.io.IOException;
import java.util.ArrayDeque;
import java.util.ArrayList;
import java.util.Arrays;
import java.util.Deque;
import java.util.List;

public class Week3graphs {

    static class El {
        int cel;
        int suly;

        El(int cel, int suly) {
            this.cel = cel;
            this.suly = suly;
        }
    }

    static class Allapot {
        int aktualis;
        List<Integer> utvonal;
        int koltseg;

        Allapot(int aktualis, List<Integer> utvonal, int koltseg) {
            this.aktualis = aktualis;
            this.utvonal = utvonal;
            this.koltseg = koltseg;
        }
    }

    static class Graf {
        List<List<El>> szomszedok;

        Graf(int csomopontokSzama) {
            szomszedok = new ArrayList<>();

            for (int i = 0; i < csomopontokSzama; i++) {
                szomszedok.add(new ArrayList<>());
            }
        }

        void iranyitottEl(int honnan, int hova, int suly) {
            szomszedok.get(honnan).add(new El(hova, suly));
        }

        void iranyitatlanEl(int a, int b, int suly) {
            szomszedok.get(a).add(new El(b, suly));
            szomszedok.get(b).add(new El(a, suly));
        }

        int meret() {
            return szomszedok.size();
        }
    }

    // a), b) BFS bejárás a kezdőcsomópontból.
    static void bfsBejaras(Graf graf, String[] nevek, int kezdo) {
        boolean[] latogatott = new boolean[graf.meret()];
        Deque<Integer> sor = new ArrayDeque<>();

        latogatott[kezdo] = true;
        sor.addLast(kezdo);

        while (!sor.isEmpty()) {
            int aktualis = sor.removeFirst();
            System.out.print(nevek[aktualis] + " ");

            for (El el : graf.szomszedok.get(aktualis)) {
                if (!latogatott[el.cel]) {
                    latogatott[el.cel] = true;
                    sor.addLast(el.cel);
                }
            }
        }

        System.out.println();
    }

    // c), d), e) BFS-sel felsorolja az összes útvonalat,
    // amelyben nincs csomópontismétlés.
    static List<Allapot> bfsUtvonalak(Graf graf, int kezdo, int cel) {
        Deque<Allapot> sor = new ArrayDeque<>();
        List<Allapot> talalatok = new ArrayList<>();

        List<Integer> kezdoUtvonal = new ArrayList<>();
        kezdoUtvonal.add(kezdo);
        sor.addLast(new Allapot(kezdo, kezdoUtvonal, 0));

        while (!sor.isEmpty()) {
            Allapot aktualis = sor.removeFirst();

            if (aktualis.aktualis == cel) {
                talalatok.add(aktualis);
                continue;
            }

            for (El el : graf.szomszedok.get(aktualis.aktualis)) {
                // Ne lépjünk olyan csomópontra, amely már szerepel az úton.
                if (!aktualis.utvonal.contains(el.cel)) {
                    List<Integer> ujUtvonal =
                            new ArrayList<>(aktualis.utvonal);
                    ujUtvonal.add(el.cel);

                    sor.addLast(
                            new Allapot(
                                    el.cel,
                                    ujUtvonal,
                                    aktualis.koltseg + el.suly
                            )
                    );
                }
            }
        }

        return talalatok;
    }

    static void kiirUtvonal(Allapot allapot, String[] nevek) {
        for (int i = 0; i < allapot.utvonal.size(); i++) {
            if (i > 0) {
                System.out.print(" -> ");
            }
            System.out.print(nevek[allapot.utvonal.get(i)]);
        }

        System.out.println(" (koltseg: " + allapot.koltseg + ")");
    }

    static void kiirOsszesUtvonal(
            Graf graf, String[] nevek, int kezdo, int cel
    ) {
        List<Allapot> utak = bfsUtvonalak(graf, kezdo, cel);

        if (utak.isEmpty()) {
            System.out.println("Nincs utvonal a ket csomopont kozott.");
            return;
        }

        System.out.println("Utvonalak:");
        for (Allapot ut : utak) {
            kiirUtvonal(ut, nevek);
        }
    }

    static void kiirLegolcsobbEsLegdragabb(
            Graf graf, String[] nevek, int kezdo, int cel
    ) {
        List<Allapot> utak = bfsUtvonalak(graf, kezdo, cel);

        if (utak.isEmpty()) {
            System.out.println("Nincs utvonal a ket csomopont kozott.");
            return;
        }

        Allapot legolcsobb = utak.get(0);
        Allapot legdragabb = utak.get(0);

        for (Allapot ut : utak) {
            if (ut.koltseg < legolcsobb.koltseg) {
                legolcsobb = ut;
            }
            if (ut.koltseg > legdragabb.koltseg) {
                legdragabb = ut;
            }
        }

        System.out.print("Legolcsobb utvonal: ");
        kiirUtvonal(legolcsobb, nevek);

        System.out.print("Legdragabb utvonal: ");
        kiirUtvonal(legdragabb, nevek);
    }

    // f) DOT fájl készítése Graphvizhez.
    static void dotFajlKeszit(
            String fajlnev, Graf graf, String[] nevek, boolean iranyitott
    ) {
        String kapcsolat = iranyitott ? "->" : "--";
        String tipus = iranyitott ? "digraph" : "graph";

        try (FileWriter fajl = new FileWriter(fajlnev)) {
            fajl.write(tipus + " G {\n");

            for (int i = 0; i < graf.meret(); i++) {
                for (El el : graf.szomszedok.get(i)) {
                    // Irányítatlan élt csak egyszer írunk ki.
                    if (iranyitott || i < el.cel) {
                        fajl.write(
                                "  \"" + nevek[i] + "\" "
                                + kapcsolat + " \"" + nevek[el.cel]
                                + "\" [label=\"" + el.suly + "\"];\n"
                        );
                    }
                }
            }

            fajl.write("}\n");
            System.out.println("Elkeszult: " + fajlnev);
        } catch (IOException e) {
            System.out.println(
                    "Nem sikerult kiirni a fajlt: " + fajlnev
            );
        }
    }

    public static void main(String[] args) {
        String[] nevek = {"A", "B", "C", "D"};
        int n = nevek.length;

        // a) Irányítatlan gráf BFS bejárása.
        Graf iranyitatlan = new Graf(n);
        iranyitatlan.iranyitatlanEl(0, 1, 1); // A -- B
        iranyitatlan.iranyitatlanEl(0, 2, 1); // A -- C
        iranyitatlan.iranyitatlanEl(1, 3, 1); // B -- D
        iranyitatlan.iranyitatlanEl(2, 3, 1); // C -- D

        System.out.println("a) BFS iranyitatlan grafon, A-bol:");
        bfsBejaras(iranyitatlan, nevek, 0);

        // b) Irányított gráf BFS bejárása.
        Graf iranyitott = new Graf(n);
        iranyitott.iranyitottEl(0, 1, 1); // A -> B
        iranyitott.iranyitottEl(0, 2, 1); // A -> C
        iranyitott.iranyitottEl(1, 3, 1); // B -> D
        iranyitott.iranyitottEl(2, 3, 1); // C -> D

        System.out.println("\nb) BFS iranyitott grafon, A-bol:");
        bfsBejaras(iranyitott, nevek, 0);

        // c) Összes útvonal A-ból D-be az irányított gráfban.
        System.out.println("\nc) Osszes utvonal A-bol D-be:");
        kiirOsszesUtvonal(iranyitott, nevek, 0, 3);

        // d) Súlyozott, irányítatlan gráf.
        Graf sulyozottIranyitatlan = new Graf(n);
        sulyozottIranyitatlan.iranyitatlanEl(0, 1, 10); // A -- B: 10
        sulyozottIranyitatlan.iranyitatlanEl(1, 2, 15); // B -- C: 15
        sulyozottIranyitatlan.iranyitatlanEl(0, 2, 40); // A -- C: 40
        sulyozottIranyitatlan.iranyitatlanEl(2, 3, 20); // C -- D: 20
        sulyozottIranyitatlan.iranyitatlanEl(1, 3, 8);  // B -- D: 8

        System.out.println(
                "\nd) Legolcsobb es legdragabb utvonal A-bol C-be:"
        );
        kiirLegolcsobbEsLegdragabb(
                sulyozottIranyitatlan, nevek, 0, 2
        );

        // e) Súlyozott, irányított gráf.
        Graf sulyozottIranyitott = new Graf(n);
        sulyozottIranyitott.iranyitottEl(0, 1, 10); // A -> B: 10
        sulyozottIranyitott.iranyitottEl(1, 2, 15); // B -> C: 15
        sulyozottIranyitott.iranyitottEl(0, 2, 40); // A -> C: 40
        sulyozottIranyitott.iranyitottEl(2, 3, 20); // C -> D: 20
        sulyozottIranyitott.iranyitottEl(1, 3, 8);  // B -> D: 8

        System.out.println(
                "\ne) Legolcsobb es legdragabb utvonal A-bol D-be:"
        );
        kiirLegolcsobbEsLegdragabb(
                sulyozottIranyitott, nevek, 0, 3
        );

        // f) Gráfok vizualizációja DOT fájlokkal.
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
    }
}