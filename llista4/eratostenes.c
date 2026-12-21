/* Aquest programa dona els nombres primers menors que 5000 usant el garbell d'Eratòstenes
 * Autor: Oriol Giner Díaz
 */
#include<stdio.h>
#include<stdlib.h>

#define N 5000

int main(){
	int *p, i, j;
	p = (int *)malloc(N*sizeof(int));
	/* Emplenar el vector p amb numeros del 1 al N*/
	for(i=0; i<N; i++){
		*(p+i)=i+1;
	}
	/* Comprovar multiples de 2, 3, ..., N i canviar per -1 */
	for(i=2; i<N; i++){
		for(j=0; j<N; j++){
			if(*(p+j)!=i && *(p+j)%i == 0){
				*(p+j)=-1;
			}
		}
	}
	printf("Els nombres primers del 1 al %d són:\n", N);
	/* Printar els valors diferents a -1 */
	for(i=0; i<N; i++){
		if(*(p+i)!=-1){
			printf("%d ", *(p+i));
		}
	}
	printf("\n");
	free(p);
	return 0;
}
 
