/*
Zur Abgabe einen branch `iprg-b01` erstellen und pushen, in dem als einzige Datei die `01ex.c` liegt.
*/

/*
Um die Tests für dieses Blatt zu kompilieren und zu starten, führen Sie den folgenden Befehl aus:
clang -std=c11 -g -Wall -Werror 01ex_test.c -o 01ex_test.o -lm && ./01ex_test.o

Wir empfehlen, mit möglichst streng eingestelltem valgrind zu testen, denn so testen wir auch auf dem Server:
clang -std=c11 -g -Wall -Werror 01ex_test.c -o 01ex_test.o -lm && valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./01ex_test.o
*/

#include "array_visualizer.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

/*
Aufgabe 1:
Machen Sie sich in dieser Aufgabe mit dem `Visualizer` (siehe array_visualizer.h) vertraut.
Nutzen Sie die `visualizer_append_array` Funktion, um die Tests zum durchlaufen zu bringen.

Tipp 1: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
Tipp 2: Jede weitere Zeile wird aus der Zeile davor durch eine einfache Modifikation gewonnen. Die Modifikation ist immer die gleiche.
*/
void warmup(Visualizer *v, uint8_t *arr, size_t len)
{

    for (size_t i = 0; i < len; i++) // äußere Schleife: wird nach len-Schritten abgebrochen
    
    {
        visualizer_append_array(v, arr); // Erinnerung: Funktion, um die Tests zu durchlaufen
        for (size_t j = len - 1; j > 0; j--) // innere Schleife
        {
            arr[j] = arr[(j - 1)]; 
            // Jeder Wert an der Position j erhält den Wert seines linken Nachbarn (arr[j - 1])
            // Das erste Element (arr[0]) bleibt bei dieser Methode unverändert. Es wird immer nur das Array nach rechts verschoben und dabei das erste Element dupliziert.
        }
    }
}

/*
Aufgabe 2:
Bringen Sie die Tests zum durchlaufen.

Tipp: Die erste Zeile im erzeugten Bild stellt das Eingabearray dar.
*/
void sort_it(Visualizer *v, uint8_t *arr, size_t len)
{
    for (size_t i = 1; i <= len; i++) // äußere Schleife: bricht ab bei len+1
    {
        visualizer_append_array(v, arr);
        // innere Schleife
        int key = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > key) // die korrekte Position für den key im bereits sortierten Teilarray wird gesucht
        {
            arr[j + 1] = arr[j]; // das aktuelle Element wird eine Position nach rechts geshifted
            j = j - 1;
        }
        arr[j + 1] = key; // insertion sort
    }
}

