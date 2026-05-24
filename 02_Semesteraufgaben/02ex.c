/*
Zur Abgabe einen branch `iprg-b02` erstellen und pushen, in dem als einzige Datei die `02ex.c` liegt.
*/

/*
Um die Tests für dieses Blatt zu kompilieren und zu starten, führen Sie den folgenden Befehl aus:
clang -std=c11 -g -Wall -Werror 02ex_test.c -o 02ex_test.o -lm && ./02ex_test.o

Wir empfehlen, mit möglichst streng eingestelltem valgrind zu testen, denn so testen wir auch auf dem Server:
cg -Walllang -std=c11 - -Werror 02ex_test.c -o 02ex_test.o -lm && valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./02ex_test.o
*/

#include "array_visualizer.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

/*
Aufgabe 1:
Visualisieren Sie (wie auf dem Semesteraufgabenblatt 1) den folgenden Sortieralgorithmus:

- Wiederhole `len + 1` mal:
    - In der ersten, dritten, fünften, etc. Wiederholung, tausche die Zahlen an allen *geraden* Positionen im Array mit ihrem rechten Nachbarn, falls der rechte Nachbar kleiner ist.
    - In den anderen Wiederholungen, tausche die Zahlen an allen *ungeraden* Positionen im Array mit ihrem rechten Nachbarn, falls der rechte Nachbar kleiner ist.

Tipp 1: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
Tipp 2: Jede weitere Zeile entspricht dem Array am Ende einer Wiederholung.
*/
void swap_sort(Visualizer *v, uint8_t *arr, size_t len)
{
    visualizer_append_array(v, arr);

    size_t start; // Variable für den Startindex (0 oder 1).

    for (size_t iteration = 1; iteration < len + 1; iteration++)
    {

        if (iteration % 2 == 0) // gerade Array beginnt ab den Index 0
        {
            start = 1; // ungerade Indizes: 1,3,5,7,9
        }
        else // ungerade Array beginnt ab den Index 1
        {
            start = 0; // gerade Indizes: 0,2,4,6,8
        }
        for (size_t i = start; i < len - 1; i = i + 2) // wegen Paaren +2
        {
            if (arr[i] > arr[i + 1]) 
            {
                // arr[i] und arr[i + 1] werden vertauscht, wenn arr[i] größer ist als arr[i + 1]
                uint8_t temp = arr[i]; // temp = arr[i] = 5
                arr[i] = arr[i + 1]; // arr[i] = 4
                arr[i + 1] = temp; // arr[i+1] = 5
            }
        }

        visualizer_append_array(v, arr);
    }
}