/* Resol equacions de segon grau donats els coeficients a, b i c
 * Autor: Oriol Giner Díaz */
#include<stdio.h>
#include<math.h>
int main(void){
	float a, b, c, d;
	printf("Introdueix A: ");
	scanf("%f", &a);
	printf("Introdueix B: ");
	scanf("%f", &b);
	printf("Introdueix C: ");
	scanf("%f", &c);

	/* Calculem el nombre dintre de l'arrel per saber si la solució serà complexa o no*/
	d = b*b - 4*a*c;
	if(d>=0){
		d = sqrt(d);
		printf("Les solucions són: %f i %f \n", (-b+d)/(2*a), (-b-d)/(2*a));
	} else {
		float real, imaginaria;
		d = sqrt(-d);
		real = -b/(2*a);
		imaginaria = d/(2*a);
		printf("Les solucions són: %f+%fi i %f-%fi \n", real, imaginaria, real, imaginaria);
	}
	return 0;
}
