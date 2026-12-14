/* Aquest programa descomposa un nombre en els seus factors primers
 * Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>
int multi(int *n, int p);
int main(void)
{
    int n, p = 2, potencia;
    printf("Introdueix el teu nombre a descomposar: ");
    if (scanf(" %d", &n) != 1 || n <= 1)
    {
        puts("La dada introduida es incorrecte, finalitzant...\n");
        return 1;
    }
    /* Primer bucle amb el dos, després 3 amb increment de 2
    D'aquesta manera ens estalviem els parells, que sabem que no són primers
    */

    printf("Pel valor %d tenim:\n", n);
    potencia = multi(&n, p);
    if (potencia > 0)
        printf("\t Divisor primer: %d, potència: %d\n", p, potencia);
    for (p = 3; p <= n; p += 2)
    {
        potencia = multi(&n, p);
        if (potencia > 0)
        {
            printf("\t Divisor primer: %d, potència: %d\n", p, potencia);
        }
    }

    return 0;
}
int multi(int *n, int p)
{
    int i = 0;
    while (*n % p == 0)
    {
        *n /= p;
        i++;
    }
    return i;
}