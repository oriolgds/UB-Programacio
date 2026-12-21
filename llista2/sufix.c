/* Aquest programa, donats dos enters positius, diu si un és sufix de l'altre
 * Autor: Oriol Giner Díaz
 */
#include <stdio.h>

int main(void)
{
    unsigned int x, y;
    printf("Introdueix dos nombres enters positius per comprobar sufixos: ");
    scanf("%u %u", &x, &y);

    /* Rotació de variables perquè x sigui sempre major a y*/
    if (y > x)
    {
        unsigned int temp = y;
        y = x;
        x = temp;
    }
    if (y == x)
    {
        printf("Els dos nombres són iguals, per tant un és sufix de l'altre i a la inversa\n");
    }
    else
    {
        /* Amb comprovar que l'ultim digit dels dos nombres és igual és suficient, ja que, això ja implica que són sufixos*/
        if (x % 10 == y % 10)
        {
            printf("%d és sufix de %d\n", y, x);
        }
        else
        {
            printf("No hi ha sufixos entre els nombres %d i %d\n", y, x);
        }
    }

    return 0;
}
