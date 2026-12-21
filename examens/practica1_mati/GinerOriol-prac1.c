/* Aquest programa, donats dos nombres i una llista de valors, calcula el màxim i el percentatge de valors majors que la mitjana
 * Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>

int main(void)
{
    double a, b, n, max, m;
    int i = 1, j = 0, max_p = 1;
    scanf(" %lf %lf", &a, &b);
    if (a > b)
    {
        double temp = a;
        a = b;
        b = temp;
    }
    m = (a + b) / 2;
    while (scanf(" %lf", &n) == 1 && n < b && n > a)
    {
        if (n > max)
        {
            max = n;
            max_p = i;
        }
        if (n > m)
        {
            j++;
        }
        i++;
    }
    printf("El maxim és %f i ocupa la posició %d\n"
           "El percentatge del major que %f és %f\n",
           max, max_p, m, (float)(j) / (i - 1) * 100);

    return 0;
}