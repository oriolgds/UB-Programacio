/* Aquest programa, donats 3 nombres reals, els ordena de menor a major
 * Autor: Oriol Giner Díaz */
#include<stdio.h>

int main(void){
	float x, y, z;
	printf("Introdueix X: ");
	scanf("%f", &x);
	printf("Introdueix Y: ");
	scanf("%f", &y);
	printf("Introdueix Z: ");
	scanf("%f", &z);
	printf("Aqui tens la teva secuencia ordenada: ");
	if (x>y && y>z){
		printf("%f %f %f", z, y, x);
	} else if (y>z && z>x){
		printf("%f %f %f", x, z, y);
	} else {
		printf("%f %f %f", y, x, z);
	}
	printf("\n");
	return 0;
}
