/*
Zur Abgabe einen branch `iprg-b09` erstellen und pushen, in dem als einzige Datei die `09ex.c` liegt.
*/

/*
Um die Tests für dieses Blatt zu kompilieren und zu starten, führen Sie den folgenden Befehl aus:
clang -std=c11 -g -Wall -Werror 09ex_test.c -o 09ex_test.o -lm && ./09ex_test.o

Wir empfehlen, mit möglichst streng eingestelltem valgrind zu testen, denn so testen wir auch auf dem Server:
clang -std=c11 -g -Wall -Werror 09ex_test.c -o 09ex_test.o -lm && valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./09ex_test.o
*/

#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "tree.h"
#include "array.h"

/*
Aufgabe 1:

Gegeben ein linksvollständiger Binärbaum `t`, geben Sie zurück, ob `t` die min-heap Eigenschaft erfüllt.
*/
bool is_min_heap(TreeNode *t)
{

    if (t == NULL)
    {

        return true;
    }

    bool left_ = t->left == NULL || t->item <= t->left->item; // Überprüfe, ob der linke Knoten kleiner oder gleich dem aktuellen Knoten ist
    bool right_ = t->right == NULL || t->item <= t->right->item; // das gilt auch für den rechten

    return left_ && right_ && is_min_heap(t->left) && is_min_heap(t->right); // überprüfe, ob der aktuelle Knoten und seine Kinder die Min-Heap-Eigenschaften erfüllen 
}

/*
Aufgabe 2:

Gegeben ein Array `arr`, geben Sie den zugehörigen linksvollständigen Binärbaum zurück.
*/
TreeNode *array_to_tree(Array arr)
{
    if (arr.len == 0)
    {
        return NULL;
    }

    TreeNode **nodes = malloc(arr.len * sizeof(TreeNode *)); // ein Array von TreeNode-Pointern erstellen
    for (size_t i = 0; i < arr.len; i++)
    {
        nodes[i] = malloc(sizeof(TreeNode)); // neuen TreeNode erstellen
        nodes[i]->item = arr.arr[i]; // den Wert des TreeNodes setzen
        nodes[i]->left = NULL;
        nodes[i]->right = NULL;
    }

// Binärbaum
    for (size_t i = 0; i < arr.len; i++)
    {
        if (2 * i + 1 < arr.len)
        {
            nodes[i]->left = nodes[2 * i + 1]; // setze dn linken Knoten auf den nächsten Knoten im Array
        }
        if (2 * i + 2 < arr.len)
        {
            nodes[i]->right = nodes[2 * i + 2]; // dasselbe für den rechten Knoten
        }
    }

    TreeNode *root = nodes[0]; // der Wurzelknoten wird uf den ersten Knoten im Array zurückgesetzt
    free(nodes); // free: Speicherfreigabe
    return root;
}
