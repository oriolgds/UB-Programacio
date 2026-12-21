/* Aquest programa calcula les arrels d'un polinomi mònic amb el mètode de Durand-Kerner (admet complexes) (aproxima x^6-1)
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double fr(double a, double b);
double fi(double a, double b);
void print_solucions(int *solucions, double *r, double *z);

int main(void)
{
    int solucions = 6;
    double r[6], z[6], tol;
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

    print_solucions(&solucions, r, z);

    for (i = 0; i < iterMax; i++)
    {
        int c = 0;
        for (j = 0; j < solucions; j++)
        {
            double mr = 1, mi = 0, r0, z0;
            /* Calcular el multiplicatori del denominador */
            for (k = 0; k < solucions; k++)
            {
                /* Definim la multiplicació i la divisió de complexos:
                 * z1 = (a + bi); z2 = (c + di)
                 * z1 · z2 = (ac-bd) + (ad+bc)i
                 * z1/z2 = (ac+bd)/(c^2+d^2) + (bc-ad)/(c^2+d^2)i
                 *
                 * En aquest cas a=r[j] b=z[j] c=r[k] d=z[k]
                 */
                if (k != j)
                {
                    double dr = r[j] - r[k];
                    double dz = z[j] - z[k];
                    double tmp = mr * dr - mi * dz;
                    mi = mr * dz + mi * dr;
                    mr = tmp;
                }
            }
            r0 = r[j];
            z0 = z[j];

            double a = fr(r0, z0);
            double b = fi(r0, z0);
            double den = mr * mr + mi * mi;

            r[j] = r0 - (a * mr + b * mi) / den;
            z[j] = z0 - (b * mr - a * mi) / den;

            if (fabs(r[j] - r0) < tol && fabs(z[j] - z0) < tol)
            {
                c++;
            }
        }
        /* Quan c = solucions, vol dir que per totes les solucions es compleix el requisit de la tolerància*/
        if (c >= solucions)
            break;
    }
    printf("\n\nResultat final:\n");
    print_solucions(&solucions, r, z);
    return 0;
}

/* Aquest funció dona la part real de f(a+bi) on f(z) = x^6-1*/
double fr(double a, double b)
{
    double a2 = a * a, a4 = a2 * a2, a6 = a4 * a2;
    double b2 = b * b, b4 = b2 * b2, b6 = b4 * b2;
    return a6 - 15.0 * a4 * b2 + 15.0 * a2 * b4 - b6 - 1.0;
}

/* Aquest funció dona la part imaginaria de f(a+bi) on f(z) = x^6-1*/
double fi(double a, double b)
{
    double a2 = a * a, a3 = a2 * a, a5 = a3 * a2;
    double b2 = b * b, b3 = b2 * b, b5 = b3 * b2;
    return 6.0 * a5 * b - 20.0 * a3 * b3 + 6.0 * a * b5;
}

void print_solucions(int *solucions, double *r, double *z)
{
    int i = 0;
    for (i = 0; i < *solucions; i++)
    {
        printf("Solució %d: %g + %gi\n", i + 1, r[i], z[i]);
    }
    return;
}