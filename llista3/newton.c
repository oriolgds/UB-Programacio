/* Aquest programa calcula el zero de una funció amb el mètode de Newton-Raphson
La principal novetat
és que no utilitza bucles,
si no que utilitza una funció recursiva
Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>
double newton_raphson(double x0, double *tol, long *iterMax, long i);
int main(void)
{
    double tol, x0;
    long int iterMax, e;
    printf("Introdueix x0: ");
    scanf(" %lf", &x0);
    printf("Introdueix e per tol=10^e : ");
    scanf(" %li", &e);
    tol = pow(10, e);
    printf("Introdueix e per iterMax=10^e : ");
    scanf(" %li", &e);
    iterMax = pow(10, e);
    e = 0;
    printf("El resultat de l'aproximació és: %f\n", newton_raphson(x0, &tol, &iterMax, e));
    return 0;
}

double newton_raphson(double x0, double *tol, long *iterMax, long i)
{
    double fx = x0 * x0 * x0 - 2 * x0 * x0 + 5 * x0 + 3, dfx = 3 * x0 * x0 - 4 * x0 + 5;
    double x1 = x0 - (fx / dfx);
    double fx1 = x1 * x1 * x1 - 2 * x1 * x1 + 5 * x1 + 3;

    if (fabs(x1 - x0) < *tol || fabs(fx1) < *tol || i > *iterMax)
    {
        return x1;
    }
    else
    {
        return newton_raphson(x1, tol, iterMax, i + 1);
    }
}