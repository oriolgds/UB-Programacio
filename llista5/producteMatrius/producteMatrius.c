/* Aquesta funció calcula el producte de dues matrius
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
double **prodMat(int filC, int colC, double **c, int filD, int colD, double **d){
	double **p;
	int i, j, k;
	if(colC != filD) return NULL;
	p = (double **)malloc(filC * sizeof(double *));
	if(p == NULL){
		exit(1);
	}
	for(i = 0; i < filC; i++){
		*(p+i) = (double *)malloc(colD * sizeof(double));
		if(p[i] == NULL){
			exit(1);
		}
	}
	/* Ja tenim la matriu producte inicialitzada, calculem el producte */
	for(i = 0; i < filC; i++){
		for(j = 0; j < colD; j++){
			p[i][j] = 0.0;
			for(k = 0; k < colC; k++){
				p[i][j] += c[i][k] * d[k][j];
			}
		}
	}
	return p;
}

