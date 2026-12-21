/* Aquest programa descompon els nombres en factors primers
 * Autor: Oriol Giner Díaz
 */

#include <stdio.h>

int main(void)
{
    /* En C90, totes les declaracions van a l'inici del bloc */
    unsigned long n;
    unsigned long prime;
    unsigned long j;

    printf("\nIntrodueix el nombre o nombres separats per espais a descomposar en factors primers (0 per sortir): ");

    while (scanf("%lu", &n) == 1 && n > 0)
    {
        printf("%lu = ", n);

        if (n == 1)
        {
            printf("1 (1)\n");
            continue;
        }

        /* 1. Dividim entre 2 per treure tots els factors parells */
        j = 0;
        while (n % 2 == 0)
        {
            n /= 2;
            j++;
        }
        if (j > 0)
        {
            printf("2 (%lu) ", j);
        }

        /* 2. Provem només divisors impars fins a l'arrel quadrada de n */
        for (prime = 3; prime * prime <= n; prime += 2)
        {
            j = 0;
            while (n % prime == 0)
            {
                n /= prime;
                j++;
            }
            if (j > 0)
            {
                printf("%lu (%lu) ", prime, j);
            }
        }

        /* 3. Si el que queda de n és més gran que 1, és un factor primer */
        if (n > 1)
        {
            printf("%lu (1) ", n);
        }

        printf("\n");
    }

    return 0;
}