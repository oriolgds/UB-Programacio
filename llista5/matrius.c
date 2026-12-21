/* Aquest programa calcula el producte d'una matriu tridiagonal per un vector
 * Autor: Oriol Giner Díaz
 */
#include<stdio.h>
#include<stdlib.h>
double *prodMatTriVect(int n, double *a, double *b, double *c, double *w);
void printarVectors(double *v, int n){
    int i;
    for(i = 0; i < n; i++){
        printf("%3.3e  ", v[i]);
    }
    printf("\n");
}
int main(void){
    FILE *fit;
    int n, i;
    char name[20];
    double *a, *b, *c, *w;    
    printf("Introdueix el nom del fitxer: ");
    if(scanf(" %s", name) != 1) exit(1);
    fit = fopen(name, "r");
    if(fit == NULL){
        printf("Error al obrir el fitxer %s", name); 
        exit(80);
    }
    /* Llegir n del arxiu */
    if(fscanf(fit, " %d", &n) != 1) exit(1);
    /* Inicialitzar vectors */
    a = (double *) malloc(n * sizeof(double));
    b = (double *) malloc((n-1) * sizeof(double));
    c = (double *) malloc((n-1) * sizeof(double));
    w = (double *) malloc(n * sizeof(double));
    if(a == NULL || b == NULL || c == NULL || w == NULL) exit(50);
    /* Llegir els vectors a, b, c */
    fscanf(fit, " %lf", &a[0]);
    fscanf(fit, " %lf", &c[0]);
    for(i = 1; i < n - 1; i++){
        fscanf(fit, " %lf", &b[i - 1]);
        fscanf(fit, " %lf", &a[i]);
        fscanf(fit, " %lf", &c[i]);
    }
    fscanf(fit, " %lf", &b[n-2]);
    fscanf(fit, " %lf", &a[n-1]);
    /* Llegir els valors de u */
    for(i = 0; i < n; i++){
        fscanf(fit, " %lf", &w[i]);
    }
    /*printarVectors(a, n); printarVectors(b, n - 1); printarVectors(c, n - 1); printarVectors(w, n); */
    w = prodMatTriVect(n, a, b, c, w);
    printf("vector producte:\n");
    printarVectors(w, n);
    free(a);
    free(b);
    free(c);
    free(w);
    return 0;
}
double *prodMatTriVect(int n, double *a, double *b, double *c, double *w){
    double *u;
    int i;
    u = (double *) calloc(n, sizeof(double));
    u[0] = a[0] * w[0] + c[0] * w[1];
    for(i = 1; i < n - 1; i++){
        u[i] = b[i-1]*w[i-1] + a[i]*w[i] + c[i]*w[i+1];
    }
    u[i] = b[n-2]*w[n-2] + a[n-1]*w[n-1];
    free(w);
    return u;
}