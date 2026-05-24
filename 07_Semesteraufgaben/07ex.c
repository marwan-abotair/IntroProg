/*
Zur Abgabe einen branch `iprg-b07` erstellen und pushen, in dem als einzige Datei die `07ex.c` liegt.
*/

/*
Um die Tests für dieses Blatt zu kompilieren und zu starten, führen Sie den folgenden Befehl aus:
clang -std=c11 -g -Wall -Werror 07ex_test.c -o 07ex_test.o -lm && ./07ex_test.o

Wir empfehlen, mit möglichst streng eingestelltem valgrind zu testen, denn so testen wir auch auf dem Server:
clang -std=c11 -g -Wall -Werror 07ex_test.c -o 07ex_test.o -lm && valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./07ex_test.o
*/

#include "array_visualizer.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

/*
Aufgabe 1:
Bringen Sie die Tests zum durchlaufen.

Tipp 1: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
*/

// Merge Sort

void merge(Visualizer *v, uint8_t *array, size_t start, size_t mid, size_t end)
{
    size_t n1 = mid - start + 1; // Anzahl der Elemente der linke Hälfte
    size_t n2 = end - mid;       // rechte

    // malloc speichert die Speicheradresse
    uint8_t *left = malloc(n1 * sizeof(uint8_t));
    uint8_t *right = malloc(n2 * sizeof(uint8_t));

    for (size_t i = 0; i < n1; i++)
    {                               // linke Hälfte kopieren
        left[i] = array[start + i]; // die Elemente
    }
    for (size_t j = 0; j < n2; j++)
    { // rechte
        right[j] = array[mid + 1 + j];
    }

    size_t i = 0, j = 0, k = start;
    while (i < n1 && j < n2)
    {
        if (left[i] < right[j])
        {
            array[k++] = left[i++];
        }
        else
        {
            array[k++] = right[j++];
        }
    }

    while (i < n1)
    {
        array[k++] = left[i++];
    }

    while (j < n2)
    {
        array[k++] = right[j++];
    }

    // Speicher freigeben
    free(left);
    free(right);

    visualizer_append_array(v, array); // sortiertes Array wird hinzugefügt
}

void sort_it(Visualizer *v, uint8_t *array, size_t length)
{
    visualizer_append_array(v, array); // Eingabearray wird hinzugefügt

    for (size_t width = 1; width < length; width = width * 2)
    {
        for (size_t start = 0; start < length - width; start = start + 2 * width)
        {
            size_t mid = start + width - 1;
            size_t end;
            if (start + 2 * width - 1 < length)
            { // Abbruchbedingung; falls das Array zu klein ist wird die Sortierung abgebrochen
                end = start + 2 * width - 1;
            }
            else
            {
                end = length - 1;
            }
            merge(v, array, start, mid, end); // sortiere das Teilaary
        }
    }

    visualizer_append_array(v, array); // sortiertes Array wird hinzugefügt
}