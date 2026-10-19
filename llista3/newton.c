/* Aquest programa calcula el zero de una funció amb el mètode de Newton-Raphson
Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>
double newton_raphson(double x0, double *tol, long *iterMax, long *x);
int main(void)
{
    double tol, x0;
    long iterMax, e;
    printf("Introdueix x0: ");
    scanf(" %lf", &x0);
    printf("Introdueix e per tol=10^e : ");
    scanf(" %li", &e);
    tol = pow(10, e);
    printf("Introdueix e per iterMax=10^e : ");
    scanf(" %li", &e);
    iterMax = pow(10, e);
    e = 0;
    printf("El resultat de l'aproximació és: %f", newton_raphson(x0, &tol, &iterMax, &e));
    return 0;
}

double newton_raphson(double x0, double *tol, long *iterMax, long *x)
{
    double fx = *x * *x * *x - 2 * *x * *x + 5 * *x + 3, dfx = 3 * *x * *x - 4 * *x + 5;
    return .0f;
}