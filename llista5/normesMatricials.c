/* Aquest programa calcula les normes 1 i 2 d'una matriu
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
float normaA1(float **A, int n);
float normaA2(float **A, int n);
int main(){
	int n, i, j; float **a;
	printf("Escriu la dimensio nxn de la matriu: ");
	if(scanf(" %d", &n)!=1 || n < 0) return 1;
	
	a = (float **)malloc(n * sizeof(float *));
	if(a == NULL) return 1;
	/* Inicialitzar vector */
	for(i = 0; i<n; i++){
		a[i] = (float *)malloc(n * sizeof(float));
		if(a[i]==NULL) return 1;
	}
	/* Omplir matriu amb les dades de l'usuari */
	printf("Introdueix els valors de la teva matriu:\n");
	for(i=0; i<n; i++){
		for(j=0; j<n; j++){
			scanf(" %f", &a[i][j]);
		}
	}
	printf("\nNorma 1 = %f\nNorma 2 = %f\n", normaA1(a, n), normaA2(a, n));
	/* Alliberar memoria */
	for(i=0; i<n; i++){
		free(a[i]);
	}
	free(a);
	return 0;
}
float normaA1(float **A, int n){
	int i, j;
	float max = 0, aux = 0;
	/* Inicialitzar max amb el primer valor */
	for(i = 0; i<n; i++){
		max += A[i][0];
	}
	for(j = 1; j<n; j++){
		for(i = 0; i<n; i++){
			aux+=A[i][j];
		}
		if(aux>max) max = aux;
		aux = 0;
	}
	return max;
}
float normaA2(float **A, int n){
        int i, j;
        float max = 0, aux = 0;
        /* Inicialitzar max amb el primer valor */
        for(j = 0; j<n; j++){
                max += A[0][j];
        }
        for(i = 1; i<n; i++){
                for(j = 0; j<n; j++){
                        aux+=A[i][j];
                }
                if(aux>max) max = aux;
                aux = 0;
        }
        return max;
}


