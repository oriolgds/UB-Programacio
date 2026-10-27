/* Aquest programa calcula les arrels d'un polinomi monic amb el mètode de Durand-Kerner
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double f(double x);
void print_solucions(int solucions, double r[]);
int main(void)
{
	int solucions = 3;
	double r[solucions], z[solucions], tol;
	int i, j, k, iterMax;

	printf("Introdueix les iteracions maximes  iterMax=10^[i] i=");
	scanf(" %d", &iterMax);
	iterMax = pow(10, iterMax);

	printf("Introdueix la tolerancia tol=10^[i] i=");
	scanf(" %lf", &tol);
	tol = pow(10, tol);

	for (i = 0; i < solucions; i++)
	{
		printf("Introdueix aproximació %d amb valors r z tal que r+zi : ", i);
		scanf(" %lf %lf", &r[i], &z[i]);
	}

	/*print_solucions(solucions, r);*/

	for (i = 0; i < iterMax; i++)
	{
		int c = 0;
		for (j = 0; j < solucions; j++)
		{
			double m = 1, r0;
			/* Calcular el multiplicatori del denominador */
			for (k = 0; k < solucions; k++)
			{
				if (k != j)
				{
					m *= (r[j] - r[k]);
				}
			}
			r0 = r[j];
			r[j] = r0 - (f(r0) / m);
			if (fabs(f(r[j])) < tol || fabs((r[j] - r0)) < tol)
			{
				c++;
			}
		}

		if (c >= solucions)
			break;
	}
	printf("\n\nResultat final:\n");
	print_solucions(solucions, r);
	return 0;
}

double f(double x)
{
	return x * x * x - 1;
}

void print_solucions(int solucions, double r[])
{
	int i = 0;
	for (i = 0; i < solucions; i++)
	{
		printf("Solució %d: %f\n", i + 1, r[i]);
	}
	return;
}
