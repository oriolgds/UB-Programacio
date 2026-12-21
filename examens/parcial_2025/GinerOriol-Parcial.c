/* Aquest codi comprova una propietat dels nombres enters de 3 xifres amb, com a mínim, 2 xifres diferents
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>
#include <stdbool.h>
#include <math.h>

int main(void)
{
    int N;

    while (scanf("%d", &N))
    {
        int digits[3], i;
        bool diferent = false;
        /* Comprovar que el nombre té tres xifres*/
        if (!(N >= 100) && (N <= 999))
        {
            printf("N=%d\n Final de dades\n\n", N);
            break;
        }

        /* Comprovar que minim dues xifres són diferents entre elles
        Aixo és el mateix que comprovar que les tres xifres no són iguals
        */

        for (i = 0; i < 3; i++)
        {
            int f = N / pow(10, i);
            digits[i] = f % 10;
            if (i > 0 && digits[i] != digits[i - 1])
                diferent = true;
        }

        /* Si el nombre té tres xifres iguals, l'ometem */
        if (diferent)
        {
            int pas = 1;
            printf("N = %d\n", N);
            while (N != 495)
            {
                int j = 0, N1, N2, n;
                /* Utilitzem la variable n per no modificar el valor de N al fer la descomposició en primers */

                /* Actualitzar digits amb el nou valor de N*/
                for (i = 0; i < 3; i++)
                {
                    int f = N / pow(10, i);
                    digits[i] = f % 10;
                }
                /* Aquests dos bucles ordena l'array digits posant el minim a la primera posició recursivament */
                for (j = 0; j < 3; j++)
                {
                    int min = j, temp = digits[j];
                    /* Ordenar les xifres de menor a major (N1) */
                    for (i = j; i < 3; i++)
                    {
                        if (digits[i] < digits[min])
                        {
                            /* Escriure nou minim */
                            min = i;
                        }
                    }
                    /* Vol dir que el minim no esta a la primera posició
                    Podriem comprovar min != j pero no val la pena,
                    fem l'assignació igualment encara que min = j
                    */
                    digits[j] = digits[min];
                    digits[min] = temp;
                }
                /*printoutarray(digits);*/
                /* Ara ja tinc l'array ordenat de menor a major i el puc convertir en N1,
                a més N2 serà el mateix pero amb l'ordre a la inversa */
                N1 = digits[2] * 1 + digits[1] * 10 + digits[0] * 100;
                N2 = digits[0] * 1 + digits[1] * 10 + digits[2] * 100;
                N = N2 - N1;
                n = N;
                printf("\tpas %d: %d-%d = %d\n", pas++, N2, N1, N);
                /* Descomposició en factors primers */
                printf("\t\t%d = ", N);
                int prime = 2, k = 0;
                while (n % prime == 0)
                {
                    n /= prime;
                    k++;
                }
                if (k > 0)
                {
                    printf("2 (%d) ", k);
                }
                /* Fem una iteració inicial amb el dos, i d'aquesta manera podem utilitzar un increment de 2 per evitar els parells ja que no són primers */
                for (prime = 3; prime * prime < n; prime += 2)
                {
                    k = 0;
                    while (n % prime == 0)
                    {
                        n /= prime;
                        k++;
                    }
                    printf("%d (%d) ", prime, k);
                }

                printf("\n\t\tEntre %d i %d hi ha %d multiples de 25\n", N1, N2, N2 / N1);
            }
            printf("El proces ha convergit cap a N=495 en %d passos\n\n", --pas);
        }
        else
        {
            printf("N = %d El nombre no te almenys 2 xifres diferents, introdueix un altre nombre\n\n", N);
        }
    }
    return 0;
}

int printoutarray(int *pointertoarray)
{
    int i;
    printf("The digits are: ");
    for (i = 0; i < 3; i++)
    {
        printf("%d, ", pointertoarray[i]);
    }
    printf("\n");
    return 0;
}
