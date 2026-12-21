/* Aquest programa descompon els nombres en factors primers indefinidament fins que el nombre introduït sigui negatiu
 * Autor: Oriol Giner Díaz
 */

#include <stdio.h>
#include <math.h>

int main(void)
{
    unsigned n;
    printf("\nIntrodueix el nombre o nombres separats per espais a descomposar en factors primers: ");

    do
    {
        unsigned prime = 2;
        unsigned i;
        scanf(" %u", &n);
        printf("%u = ", n);
        /* Veiem quants cops es pot dividir entre 2, quants entre 3 i aixi successivament */
        /* El primer bucle aconsegueix els nombres primers, i el segon mira quants cops es pot dividir n entre aquell primer */

        while (n >= prime)
        {
            for (i = 2; i * i <= prime; i++)
            {
                if (prime % i == 0)
                {
                    /* Llavors no es primer */
                    break;
                }
            }
            if (i * i >= prime)
            {
                unsigned j = 0;
                /* Vol dir que no s'ha trobat cap divisor per aquest nombre al bucle anterior
                Per tant és primer
                */
                while (n % prime == 0)
                {
                    n = n / prime;
                    j++;
                }
                if (j > 0)
                {
                    printf("%u (%u) ", prime, j);
                }
            }
            if (prime >= 3)
                prime++; /* Ja que sabem que els parells no son primers */
            prime++;
        }
        printf("\n");
    } while (n > 0);

    return 0;
}

/* Sorpresa: probar amb el nombre 152415787*/