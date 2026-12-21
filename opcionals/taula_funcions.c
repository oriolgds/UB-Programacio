/* Aquest codi genera una taula de dues funcions f(x) i g(x) donats un interval tancat i un pas
 Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>

int main(void)
{
    double x, end, fx, gx, pas;
    printf("Introdueix en aquest format <inici>, <fi>, <pas> les dades: ");
    if (scanf(" %lf, %lf, %lf", &x, &end, &pas) != 3)
    {
        printf("Les dades no estan en el format adequat\n");
        return 1;
    }
    printf("\n\n"
           "%-7s %15s %15s\n",
           "x", "f(x)", "g(x)");
    printf("%s\n", "=======================================");
    do
    {
        fx = 4 * x * x * x - 2 * x * x + 19 * x + 8;
        gx = 3 * x * x + 2 * x * x + 5;
        printf("%-7.3f %15.3f %15.3f\n", x, fx, gx);
        x += pas;
    } while (x < end);

    return 0;
}