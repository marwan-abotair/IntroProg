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
Machen Sie sich in dieser Aufgabe mit dem `Visualizer` (siehe array_visualizer.h) vertraut.
Nutzen Sie die `visualizer_append_array` Funktion damit die Tests durchlaufen.

Tipp 1: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
*/
void warmup(Visualizer *v, uint8_t *arr, size_t len)
{
    visualizer_append_array(v, arr);
    for (size_t i = 0; i < len; i++)
    {
        uint8_t tmp = arr[0];
        for (size_t j = 0; j < len - 1; j++)
        {
            arr[j] = arr[j + 1];
        }
        arr[len - 1] = tmp;
        visualizer_append_array(v, arr);
    }
}

/*
Aufgabe 2:
Bringen Sie die Tests zum durchlaufen.

Tipp 1: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
Tipp 2: Es handelt sich um eine Abwandlung von iterativem Mergesort.
Tipp 3: `len` ist immer eine Dreierpotenz, damit Sie sich nicht mit Rundungsdetails herumschlagen brauchen.
*/

uint8_t** min_pointer(uint8_t **r0, uint8_t **r1, uint8_t **r2, uint8_t *r0max, uint8_t *r1max, uint8_t *r2max)
{
    uint8_t** min = NULL;
    if (*r0 < r0max) min = r0;
    if (*r1 < r1max && (min == NULL || **r1 < **min)) min = r1;
    if (*r2 < r2max && (min == NULL || **r2 < **min)) min = r2;
    return min;
}

void merge3(uint8_t *arr, size_t chunk_index, size_t chunk_size)
{
    uint8_t *chunks_cpy = malloc(3 * chunk_size * sizeof(uint8_t));
    for (size_t i = 0; i < 3 * chunk_size; i++)
    {
        chunks_cpy[i] = arr[chunk_index + i];
    }
    uint8_t *r0 =&chunks_cpy[0]; // r0 = chunks_cpy[0]
    uint8_t *r1 = r0 + chunk_size;
    uint8_t *r2 = r1 + chunk_size;
    uint8_t *r0max = r1;
    uint8_t *r1max = r2;
    uint8_t *r2max = r2 + chunk_size; // r2max = r2 + chunk_size	
    
    size_t arr_write_index = chunk_index * chunk_size;

    // Minimalen Pointer finden
    // scheibe den Werrt des minimalen Pointers an die aktuelle Stelle in 'arr'
    // Schreibe Wert von minimalen Pointer an die aktuelle Stelle in 'arr'
    // Schreibe minimalen Pointer eine Position nach links

uint8_t **min = min_pointer(&r0, &r1, &r2, r0max, r1max, r2max);
while (min != NULL)
{
    arr[arr_write_index] = **min;
    arr_write_index++;  
    (*min) ++;
    min = min_pointer(&r0, &r1, &r2, r0max, r1max, r2max);
}
    free(chunks_cpy);
}
void sort_it(Visualizer *v, uint8_t *arr, size_t len)
{
    size_t chunk_size = 1;
    while (chunk_size < len)
    {
        // mergen
        size_t chunk_index = 0;
        while (chunk_index * chunk_size < len)
        {
            // meine chunk_Gruppe zusammenmergen
            merge3(arr, chunk_index, chunk_size);
            chunk_index += 3;
            visualizer_append_array(v, arr);
        }
        chunk_size *= 3;
    }
}
