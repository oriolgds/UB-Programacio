/* Aquest programa calcula el percentatge de nombres múltiples de tres en un interval
 * Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>
int main(void)
{
    int n, q = 0, i = 0;
    float r;
    while (scanf("%d", &n) && fabs(n) <= 50)
    {
        if (n % 3 == 0)
            q++;
        i++;
    }
    r = (i > 0) ? (float)q / i * 100.0f : .0f;

    printf("El percentatge de nombres múltiples de tres és de %f%% \n", r);

    return 0;
}