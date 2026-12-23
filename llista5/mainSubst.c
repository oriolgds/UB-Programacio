/* Aquest programa llegeix un sistema triangular superior d'un fitxer i el resol per substitució enrere
 * Autor: Oriol Giner Díaz
 */
#include<stdio.h>
#include<stdlib.h>
void substitucio(double **matU, double *c, int n);
int main(void){
    int n, i, j;
    double **matU, *c;
    FILE *fit;
    fit = fopen("dim.dad", "r");
    if(fit == NULL){
        printf("Error al llegir el fitxer\n");
        exit(80);
    }
    /* Llegir dimensió n */
    if(fscanf(fit, " %d", &n) != 1 || n <= 0) exit(1);
    /* Inicialitzar matriu U i escriure valors */
    matU = (double **) malloc(n * sizeof(double *));
    if(matU == NULL) exit(50);
    for(i = 0; i < n; i++){
        *(matU + i) = (double *) malloc(n * sizeof(double));
        if(*(matU + i) == NULL) exit(50);
        for(j = 0; j < n; j++){
            if(fscanf(fit, " %lf", (*(matU + i) + j)) == EOF) exit(1);
        }
    }
    /* Llegir termes independents */
    c = (double *) malloc(n * sizeof(double));
    if(c == NULL) exit(50);
    for(i = 0; i < n; i++){
        if(fscanf(fit, " %lf", (c + i)) == EOF) exit(1);
    }
    fclose(fit);
    /* Comprovar que la matriu és triangular superior */
    for(i = n - 1; i > 0; i--){
        for(j = 0; j < i; j++){
            if(*(*(matU + i) + j) != 0.f){
                printf("La matriu no és triangular superior\n");
                exit(1);
            }
        }
    }
    substitucio(matU, c, n);
    /* Alliberar memòria de la matriu (ja no la necesitem)*/
    for(i=0; i<n; i++){
        free(matU[i]);
    }
    free(matU);
    /* Escriure solucions al fitxer, estan guardades al vector c */
    fit = fopen("dim.out", "w");
    if(fit == NULL){
        printf("No s'ha pogut escriure les solucions\n");
        exit(80);
    }
    fprintf(fit, "Vector solució:\nx = %f", c[0]);
    for(i=1; i<n; i++){
        fprintf(fit, ", %f", c[i]);
    }
    fclose(fit);
    free(c);
    return 0;
}