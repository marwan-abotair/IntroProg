/*
Willkommen zum vierten Übungsblatt vom Programmierkurs.

Nachdem Sie in einem Terminal mittels des 'cd' Befehls in das Verzeichnis gewechselt sind, in dem diese Datei liegt,
können Sie mit folgendem Befehl ihre Lösungen überprüfen:
clang -std=c11 -g -Wall 04practice_test.c -o 04practice_test.o -lm && ./04practice_test.o

Auf diesem Blatt geht es primär darum, komplexe Probleme erfolgreich anzugehen.
*/

#include <stdio.h>
#include "04_canvas.h"

/*
Nehme eine dreistellige Zahl, sortiere ihre Ziffern absteigend, und subtrahiere von dieser Zahl die Zahl die
sich aus den aufsteigend sortierten Ziffern ergibt.
Wiederhole, bis zwei mal in Folge die gleiche Zahl herauskommt.

Beispiel:

792 ~> 972 - 279 = 693
693 ~> 963 - 369 = 594
594 ~> 954 - 459 = 495
495 ~> 954 - 459 = 495

Gebe in dieser Funktion zurück, wie viele Schritte die dreistellige Eingabezahl 'n' braucht, um bei einer Zahl anzukommen,
bei der die sortiere-und-subtrahiere Prozedur wieder die Zahl selbst ausgibt.

Beispiele: 'kaprekar_count_steps(792) == 3', 'kaprekar_count_steps(693) == 2',
           'kaprekar_count_steps(594) == 1', 'kaprekar_count_steps(495) == 0'

Hinweis: Sollte die Eingabe 'x' kleiner als 100 sein (also weniger als 3 Dezimalstellen besitzen), sollte sie trotzdem
dreistellig behandelt werden, indem Nullen vorangesetzt werden. D.H. 64 ~> 640 - 046 = 594.
*/
int iter_kaprekar(int x){
    int d_1, d_2, d_3;
    d_1 = x % 10;
    x /= 10;
    d_2 = x % 10;
    x /= 10;
    d_3 = x;

    //printf("%d, %d, %d\n", d_1, d_2, d_3);

    int a, c;

    if (d_1 > d_2 && d_1 > d_3){
        a = d_1;
        if (d_2 > d_3){
            c = d_3;
        } else {
            c = d_2;        
        }
    }

    else if (d_2 > d_3){
        a = d_2;
        if(d_1 > d_3){
            c = d_3;
        } else {
            c = d_1;
        }
    }

    else{
        a = d_3;
        if (d_1 > d_2){
            c = d_2;
        } else{
            c = d_1;
        }
    }
    
    //printf("Post sort: \na: %d, c: %d\n", a, c);

    return (a - c) * 100 + c - a;
}

int kaprekar_count_steps(int x) {
    int counter = 0;
    int new_value;

    while(1){
        new_value = iter_kaprekar(x);
        if(new_value == x){
            break;
        }
        x = new_value;
        counter++;
    }

    return counter;
}

/*
Färbe alle Pixel (mit den Koordinaten '(x, y)') auf dem Canvas schwarz, für welche die sortiere-und-subtrahiere Aktion
von 'x' die Zahl 'y' ergibt.

Bonus: Gibt es ein Muster, dass man ausnutzen kann um 'kaprekar_count_steps' effizienter zu implementieren als
alle Schritte durchzuführen?
*/
Canvas plot_kaprekar(Canvas c) {
    for (int y = 0; y < canvas_height(c); y++){
        for(int x = 0; x < canvas_width(c); x++){
            if (iter_kaprekar(x) == y){
                canvas_set_black(c, x, y);
            }
        }
    }
    return c;
}