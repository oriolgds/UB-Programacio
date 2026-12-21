/* Calcula cos(x), on x és un nombre real, utilitzant la sèrie de Taylor
 * Autor: Oriol Giner Díaz */
#include <stdio.h>
#include <math.h>
int main(void)
{
	int n = 2;
	int signe = 1;
	double e, x;
	double numerador = 1;
	double denominador = 1;
	double c = 1;
	e = 1e-99;
	printf("Introdueix el nombre real x per computar cos(x): ");
	scanf("%lf", &x);

	while (numerador / denominador > e)
	{
		// printf("Signe: %d Numerador: %f Denominador: %f %d %d\n", signe, numerador, denominador, (n), (n-1));
		signe = signe * -1;
		numerador = numerador * x * x;
		denominador = denominador * (n) * (n-1);
		c += signe * numerador / denominador;
		n+=2;
		printf("Cos(x): %.15f\n", c);
	}

	return 0;
}
