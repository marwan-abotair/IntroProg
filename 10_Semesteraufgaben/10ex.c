/*
Zur Abgabe einen branch `iprg-b10` erstellen und pushen, in dem als einzige Datei die `10ex.c` liegt.
*/

/*
Um die Tests für dieses Blatt zu kompilieren und zu starten, führen Sie den folgenden Befehl aus:
clang -std=c11 -g -Wall -Werror 10ex_test.c -o 10ex_test.o -lm && ./10ex_test.o

Wir empfehlen, mit möglichst streng eingestelltem valgrind zu testen, denn so testen wir auch auf dem Server:
clang -std=c11 -g -Wall -Werror 10ex_test.c -o 10ex_test.o -lm && valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./10ex_test.o
*/

#include "array_visualizer.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

/*
Aufgabe 1:
Implementieren Sie folgenden Algorithmus, um ein Array zu partitionieren:

- die `pivot_position` ist initial die erste Stelle im Array
- der Wert an der `pivot_position` ist das `pivot` Element
- solange es rechts der `pivot_position` Elemente gibt, die kleiner oder gleich `pivot` sind:
    - sei `i` die Position des rechtesten solchen Elements
    - rotiere die Werte an den Positionen `pivot_position`, `pivot_position + 1` und `i` nach rechts (siehe Testoutput)
    - inkrementiere die `pivot_position`

Nutzen Sie die `visualizer_append_array` Funktion (siehe `array_visualizer.h` bzw das Semesteraufgabenblatt 01) um den Algorithmus zu visualisieren. Und nutzen Sie die vom Testrunner erstellten Bilder zum Debuggen, und falls Ihnen das zu erwartende Verhalten unklar ist.

Imaginäre Bonuspunkte, wenn Ihre Implementierung in linearzeit läuft.

Tipp: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
*/
int find_last_element(uint8_t* arr, uint8_t pivot, size_t len) {
    int i;
    for (i = len - 1; i >= 0; i--) { // Durchlauf des Arrays von hinten nach vorne
        if (arr[i] <= pivot) {
            return i; // Index des passenden Elements 
        }
    }
    return -1; // Falls kein passendes Element gefunden wurde
}
// Diese Funktion führt eine Rotation nach rechts für drei übergebene Werte durch.
void rotate_right(uint8_t* a, uint8_t* b, uint8_t* c) {
    uint8_t temp = *c; // Speichert den Wert von c temporär
    *c = *b; // Verschiebt den Wert von b nach c
    *b = *a; 
    *a = temp; 
}

// Es wird ein Pivot-Element genommen und das Array wird durch eine Reihe von Swaps (Partitionen) umgeordnet
void visualize_partition(Visualizer* v, uint8_t* arr, size_t len) {
    visualizer_append_array(v, arr); 
    if (len <= 1) { // Falls das Array leer oder nur ein Element groß ist, gibt es nichts zu partitionieren
        return;
    }

    size_t pivot_position = 0; // Startposition des Pivots auf das erste Element
    uint8_t pivot = arr[pivot_position]; 
    while (pivot_position < len - 1) { 
        // das letzte Element nach der aktuellen Pivot-Position suchen, welches kleiner oder gleich dem Pivot ist
        int i = find_last_element(arr + pivot_position + 1, pivot, len - pivot_position - 1);
        if (i != -1) { 
            int new_index = pivot_position + 1 + i;
            // das gefundene Element wird in die richtige Position gebracht
            rotate_right(&arr[pivot_position], &arr[pivot_position + 1], &arr[new_index]);
            pivot_position = pivot_position + 1; // Verschiebe die Pivot-Position nach rechts
        } else {
                 break; // beendet die Schleife, wenn kein weiteres Pivot-Eleement gefunden wurde 
        }
        visualizer_append_array(v, arr); // neuer Array-Zustand aktualisiert
    }
}

/*
Aufgabe 2:
Implementieren Sie Quicksort rekursiv, und visualisieren Sie den Algorithmus wie von den Tests verlangt.

Wählen Sie als Pivotelement stets das erste Element eines Teilarrays, und partitionieren Sie mit dem in Aufgabe 1 beschriebenen Algorithmus.

Tipp 1: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
Tipp 2: Visualisieren Sie außerdem das Array immer nachdem Sie ein Teilarray der Größe mindestens zwei partitioniert haben.
Tipp 3: Diese Funktion selbst lässt sich nicht sinnvoll rekursiv aufrufen. Schreiben Sie eine geeignete Funktion, und rufen Sie diese in `sort_quickly` auf.
*/

void quick_sort(Visualizer *v, uint8_t *arr, size_t start, size_t end)
{
    if (start < end)
    {
        // Wähle das erste Element als Pivot-Element
        size_t pivot = start, i = end;
        while (pivot < i)
        {
            if (arr[i] > arr[pivot])
            {
                // Wenn das aktuelle Element größer ist als das Pivot-Element, gehe zum nächsten Element
                i--;
            }
            else
            {
                // Wenn das aktuelle Element kleiner oder gleich dem Pivot-Element ist, tauschen
                size_t tmp = arr[pivot];
                arr[pivot] = arr[i];
                arr[i] = arr[pivot + 1];
                arr[pivot + 1] = tmp;
                pivot++; // Gehe zum nächsten Pivot-Element
            }
        }
        // Visualize  nach der Partitionierung
        visualizer_append_array(v, arr);
        // Recursive calls für die beiden Teilarrays
        if (pivot > 0) quick_sort(v, arr, start, pivot - 1);
        quick_sort(v, arr, pivot + 1, end);
    }
}

void sort_quickly(Visualizer *v, uint8_t *arr, size_t len)
{
    if (len > 0)
    {
        // Visualize vor dem Sortieren
        visualizer_append_array(v, arr);
        // Starte den Quick-Sort-Algorithmus
        quick_sort(v, arr, 0, len - 1);
    }
}