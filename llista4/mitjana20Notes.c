/* Aquest programa calcula el nombre de notes per sota de la mitjana donada una llista de 20 notes
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>

int main(void) {
    int notas[] = {85, 60, 92, 45, 78, 50, 100, 34, 67, 80, 95, 71, 55, 40, 89, 63, 75, 98, 25, 68, 90};
    int n = sizeof(notas) / sizeof(notas[0]);
    int i, per_sota = 0, sum = 0;
    float mitjana;

    /* Calculem la mitjana */
    for(i = 0; i < n; i++) {
        sum += notas[i];
    }
    mitjana = (float)sum / n;

    /* Contem els nombres per sota de la mitjana */
    for(i = 0; i < n; i++) {
        if(notas[i] < mitjana) {
            per_sota++;
        }
    }

    printf("La mitjana és %f (size: %d)\n", mitjana, n);
    printf("Hi ha %d notes per sota de la mitjana (%.2f%%) i %d per sobre de la mitjana (%.2f%%)\n", per_sota, (float)per_sota / n * 100, n - per_sota, 100 - (float)per_sota / n * 100);
    return 0;
}
