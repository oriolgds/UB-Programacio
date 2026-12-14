/* Aquest programa imprimeix matrius de n x n omplertes amb el valor n
 * Autor: Oriol Giner Díaz
*/
#include <stdio.h>

int main(void)
{
    int n;
    printf("Introdueix nombres enters per printar matrius, amb un nombre negatiu es para l'execució: ");
    while (scanf("%d", &n) > 0)
    {
        int i = 0;
        for (i = 0; i < n; i++)
        {
            int j = 0;
            for (j = 0; j < n; j++)
            {
                printf("%d ", n);
            }
            printf("\n");
        }
    }
    return 0;
}