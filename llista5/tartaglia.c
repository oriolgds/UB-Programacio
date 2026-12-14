/* Aquest programa imprimeix el triangle de Tartaglia (triangle de Pascal)
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#define s 5
void printRow(int *n, int size, int total);

int main(){
	int *n, N, i = 1, j;
	printf("Introdueix el nombre de files del triangle: ");
	if(scanf("%d", &N) != 1 || N < 1) exit(1);
	n = (int *)calloc(N, sizeof(int));
	if(n==NULL) exit(2);
	n[0]=1;
	printRow(n, 1, N);
	for(i = 2; i <= N; i++){
		n[i-1]=1;
		for(j=i-2; j>0; j--){
			n[j] = n[j] + n[j - 1];
		}
		printRow(n, i, N);	
	}
	free(n);
	return 0;
}

void printRow(int *n, int size, int total){
	int j, i;
	int space = 3 * (total - size);
	for(i=0; i<space; i++) printf(" ");
	for(j = 0; j < size; j++){
		printf("%-5d ", n[j]);
	}
	printf("\n");
	return;
}
