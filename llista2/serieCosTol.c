/* Calcula cos(x), on x és un nombre real, utilitzant la sèrie de Taylor
 * Autor: Oriol Giner Díaz */
#define M_PI 3.14159265358979323846
#include <math.h>
#include <stdio.h>

int main(void)
{
	int pas = 1000, i = 0;
	double e = 1e-10;
	printf("Amb un pas h=2π/p on p=%d s'aproximarà cos(x) a l'interval [-π,π] amb una tolerància  de 10^-10\n", pas);

	for (i = 0; i < pas; i++)
	{
		int n = 2, signe = 1;
		double numerador = 1, denominador = 1, c = 1, x = M_PI + i * M_PI / pas;
		while (numerador / denominador > e)
		{
			/* printf("Signe: %d Numerador: %f Denominador: %f %d %d\n", signe, numerador, denominador, (n), (n-1)); */
			signe = signe * -1;
			numerador = numerador * x * x;
			denominador = denominador * (n) * (n - 1);
			c += signe * numerador / denominador;
			n += 2;
		}
		printf("Valor math.h: %f vs %f valor Taylor\n", cos(x), c);
	}
	printf("\nPer tant hem fet una bona aproximació!\n");
	return 0;
}
