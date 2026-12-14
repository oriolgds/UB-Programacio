/* Aquest programa realitza el producte de dues matrius i calcula AB - BA
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
void llegirMatrius(double **c, int fil, int col);
double **reservarMatrius(int fil, int col);
void escriureMatriu(double **c, int fil, int col);
void alliberarMatriu(double **c, int fil);
double **prodMat(int filC, int colC, double **c, int filD, int colD, double **d);
int main(){
	double **c, **d, **a, **b;
	int filC, colC, filD, colD, i, j;
	printf("Introdueix les dimensions de A: ");
    if(scanf(" %d %d", &filC, &colC) != 2 || colC < 1 || filC < 1) exit(50);
    c = reservarMatrius(filC, colC);
    llegirMatrius(c, filC, colC);
    printf("Introdueix les dimensions de B: ");
    if(scanf(" %d %d", &filD, &colD) != 2 || colD < 1 || filD < 1) exit(50);
    d = reservarMatrius(filD, colD);
    llegirMatrius(d, filD, colD);
    printf("La matriu AB = \n");
    a = prodMat(filC, colC, c, filD, colD, d);
    if(a == NULL){
        printf("No s'ha pogut realitzar el producte AB\n");
    }
    else {
        escriureMatriu(a, filC, colD);
    }    
    printf("La matriu BA = \n");
    b = prodMat(filD, colD, d, filC, colC, c);
    if(b == NULL){
        printf("No s'ha pogut realitzar el producte BA\n");
    } else {
        escriureMatriu(b, filD, colC);
    }
    if(filC == filD && colC == colD && a != NULL && b!=NULL){ /* Llavors es poden restar*/
        for(i = 0; i < filC; i++){
            for(j = 0; j < colC; j++){
                a[i][j] = a[i][j] - b[i][j];
            }
        }
        printf("La matriu AB - BA = \n");
        escriureMatriu(a, filC, colC);
    }    
    else {
        printf("No s'ha pogut computar la operació AB - BA\n");
    }
    alliberarMatriu(c, filC);
    alliberarMatriu(d, filD);
    alliberarMatriu(a, filC);
    alliberarMatriu(b, filD);
    /*alliberarMatriu(ab, filC, colC);*/
    return 0;
}
double **reservarMatrius(int fil, int col){
    int i;
    double **c;
    c = (double **)malloc(fil * sizeof(double *));
    if(c == NULL) exit(1);
    for(i = 0; i < fil; i++){
        *(c+i) = (double *)malloc(col * sizeof(double));
        if(c[i] == NULL) exit(1);
    }
    return c;
}
void llegirMatrius(double **c, int fil, int col){
    int i, j;
    printf("Introdueix la matriu:\n");
    for(i = 0; i < fil; i++){
        for(j = 0; j < col; j++){
            if(scanf(" %lf", &c[i][j]) != 1) exit(50);
        }
    }
}
void escriureMatriu(double **c, int fil, int col){
    int i, j;
    for(i = 0; i < fil; i++){
        for(j = 0; j < col; j++){
            printf("%6f ", c[i][j]);
        }
        printf("\n");
    }
}
void alliberarMatriu(double **c, int fil){
    int i;
    if(c == NULL) return;
    for(i = 0; i < fil; i++){
        free(c[i]);
    }
    free(c);
    return;
}