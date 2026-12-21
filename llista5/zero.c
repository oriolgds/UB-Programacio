/* Aquest programa llegeix un polinomi i dos valors a i b, i indica si el polinomi pot tenir un zero entre a i b (teorema de Bolzano)
 * Autor: Oriol Giner Díaz
 */
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

double horner(double *p, unsigned n, double x);

int main(void){
    double a, b, *p;
    unsigned n, i;
    FILE *dad;
    char name[] = "pol.or";
    dad = fopen(name, "r");
    if(dad == NULL){
        printf("Error obrint el fitxer\n");
        exit(2);
    }
    /* Llegir el grau */
    if(fscanf(dad, " %u", &n) != 1) exit(1);
    printf("Grau %u\n", n);
    p = (double *) malloc((n+1) * sizeof(double));
    if(p == NULL) exit(50);
    /* Llegir els valors del polinomi */
    for(i = 0; i <= n; i++){
        if(fscanf(dad, " %lf", &p[i]) != 1) exit(1);
        printf("Llegit el valor p%u=%f\n", i, p[i]);
    }
    /* Llegir a i b */
    if(fscanf(dad, " %lf", &a) != 1) exit(1);
    if(fscanf(dad, " %lf", &b) != 1) exit(1);
    fclose(dad);
    /* Evaluar a a i b */
    a = horner(p, n, a);
    b = horner(p, n, b);
    free(p);
    printf("p(a) = %f\np(b) = %f\n", a, b);
    /* Bolzano */
    if(a*b < 0){
        printf("El polinomi té un 0 a l'interval [a, b]\n\n");
    }
    else {
        printf("No estem segurs de que el polinomi tingui un 0 a l'interval [a, b]\n\n");
    }
    
    return 0;
}
