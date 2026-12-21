/* Aquest programa, donats 3 nombres reals, dona el màxim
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

	if (x>y && x>z){
		printf("El nombre %f és el màxim\n", x);
	} else if (y>z){
		printf("El nombre %f és el màxim\n", y);
	} else {
		printf("El nombre %f és el màxim\n", z);
	}
	return 0;
}
