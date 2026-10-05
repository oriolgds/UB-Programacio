/* Aquest programa aproxima el valor de pi utilitzant el mètode Montecarlo
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>
#include <math.h>
#include <time.h>
int main(void)
{
    int e;
    long unsigned int N, i = 0, d = 0;
    long double x, y, result;
    printf("Per saber el nombre d'aproximacions N=10^e que vols fer, introdueix el valor de e: ");
    scanf("%d", &e);
    N = pow(10, e);
    srand(time(0));

    while (i < N)
    {
        x = (float)rand() / (float)rand();
        y = (float)rand() / (float)rand();
        printf("%Lf \n", x);
        if (x * x + y * y < 1)
        {
            /* Vol dir que el punt esta dins del cercle */
            d++;
        }
        i++;
    }
    result = d / N;
    printf("El valor aproximat de pi: %Lf", result);

    return 0;
}