/* Aquest programa comprova si s'ha aprovat un examen segons la qualificacio
 * Autor: Oriol Giner Díaz
*/
#include <stdio.h>

int main(void) {
   float qualificacio;
   printf("Quina qualificacio tens?\n");
   scanf("%f", &qualificacio);
   if (qualificacio < 5) {
      printf("Has susp�s l'examen.\n");
   } else {
      printf("Has aprovat l'examen.\n");
   }
   return 0;
}
