/* Aquest programa substitueix les vocals d'una frase per una vocal donada per l'usuari
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
#define N 200
void imprimirFrase(char *f);
int esVocal(char a);
int main(){
	char a, *f; 
	int i;
	printf("Escriu la teva vocal: ");
	/* Comprovar que s'ha introduit un caracter */
	if(scanf(" %c", &a)!=1) return 50;
	/* Comprovar que efectivament és una vocal */
	if(esVocal(a)==0) return 50;
	/* Reservar la memoria per la frase */
	f = (char*)malloc(N*sizeof(char));
	/* Llegir la frase */
	printf("Escriu la teva frase de màxim %d caràcters: ", N);
	scanf("%s", f);
	/* Printar la frase llegida */
	imprimirFrase(f);
	/* Canviar totes les vocals per a */
	for(i = 0; f[i]!='\0'; i++){
		if(esVocal(f[i])==1){
			/* Llavors es una vocal */
			f[i] = a;
			printf("Es vocal\n");
		}
		else {
			printf("No es vocal\n");
		}
	}
	imprimirFrase(f);
	return 0;
}
void imprimirFrase(char *f){
	printf("La teva frase és %s\n", f);
	return;
}
