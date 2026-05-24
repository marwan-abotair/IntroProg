#include <stdio.h>

int main() {
    /*
    - alle Zahlen von 0 bis 30 Sekunden
    - alle Zahlen, die durch 3 teilbar: "Fizz!"
    - alle Zahlen, die durch 5 teilbar; "Buzz!"
    - alle Zahlen, die durch 3 und 5 teilbar; "Fizzbuzz!"
    */
   for(int i=0; i<=30;i++) 
   {
    if((i % 3 == 0) && (i % 5 == 0)) {
        printf("Fizz!");
   } else if (i % 5 == 0) {
    printf("Buzz!\n");
    } else if (i % 3 == 0 ) {
        printf("FizzBuzz!\n");
    } else {
        printf("%d\n", i);
    }
   }
   return
}