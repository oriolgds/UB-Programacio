/* Aquest programa aproxima el valor de pi utilitzant el mètode de Monte Carlo
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
int main(void)
{
    int e;
    unsigned long int N, i = 0, d = 0;
    long double x, y, result;
    printf("Per saber el nombre d'aproximacions N=10^e que vols fer, introdueix el valor de e: ");
    scanf("%d", &e);
    N = pow(10, e);
    srand(time(0));

    while (i < N)
    {
        x = (long double)(rand()) / RAND_MAX;
        y = (long double)(rand()) / RAND_MAX;
        /*printf("X: %Lf Y: %Lf \n", x, y);*/
        if (x * x + y * y < 1)
        {
            /* Vol dir que el punt esta dins del cercle */
            d++;
        }
        i++;
    }
    result = (long double)d / N * 4.0f;
    printf("N=%ld d=%ldEl valor aproximat de pi: %Lf\n", N, d, result);

    return 0;
}