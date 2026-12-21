/* Aquest programa calcula una successió recursiva i els quocients entre termes consecutius
 * Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>
int main(void)
{
    int a = 1, b = 1, n, x0 = 2, x1 = 1;

    printf(
        " n            x_n                           quocient\n"
        "===          =====                         ==========\n"
        "0           %.8e\n"
        "1           %.8e                     %.8e\n", (float)x0, (float)x1, (float)x1/x0
    );
    for (n = 2; n < 50; n++)
    {
        int x2 = a * x1 + b * x0;
        x0 = x1;
        x1 = x2;
        printf(
        "%d           %.8e                     %.8e\n", n, (float)x2, (float)x1/x0);
    }

    return 0;
}