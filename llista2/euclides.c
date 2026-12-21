/* Aquest algorisme calcula el mcd utilitzant l'algorisme d'Euclides
 * Autor: Oriol Giner Díaz */

#include<stdio.h>

int main(void){
	int a, b, r, x, y;
	printf("Introdueix a: ");
	scanf("%d", &a);
	printf("Introdueix b: ");
	scanf("%d", &b);
	x = a; y = b;
	r = a % b;
	while(r>0){
		a = b;
		b = r;
		r = a % b;
	}
	printf("El mcd és %d\n", b);
	printf("El mcm és %d\n",(x*y)/b); 
	return 0;
}
