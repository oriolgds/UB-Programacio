/* Aquest programa simula temperatures diàries d'una setmana i calcula mitjanes, màximes i mínimes
 * Autor: Oriol Giner Díaz
*/
/* 36. Llegiu un nombre enter T (nombre de dies).
Simuleu la temperatura diària d’una ciutat generant valors aleatoris reals entre −5.0 i 35.0.
Cada 7 dies (una setmana) mostreu la temperatura mitjana d’aquella setmana, la màxima i la mínima.
Al final indiqueu quantes setmanes han tingut mitjana superior a 20.0 i el dia (número d’ordre) en què s’ha registrat la temperatura més alta de tot el període.
Useu srand i RAND_MAX. (temperaturesSetmanals.c)
*/
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main(void)
{

    int T, t, absolute_max = 1, mitjana_sup_20 = 0;
    float mitjana, max = -10.0f, min = 40.0f, absolute_max_value = -10.0f;
    srand((unsigned int)time(0));

    printf("Introdueix el nombre de dies: ");
    scanf(" %d", &T);
    for (t = 1; t <= T; t++)
    {
        float temp = ((float)rand() / RAND_MAX) * (35.0f + 5.0f) -5.0f;
        if (temp > max)
            max = temp;
        if (temp < min)
            min = temp;
        if (temp > absolute_max_value)
        {
            absolute_max = t;
            absolute_max_value = temp;
        }
        mitjana = (((t % 7) - 1) * mitjana + temp) / (t % 7 == 0 ? 7 : t % 7);
        printf("Dia %d: %fºC\n", t, temp);
        /* S'ha acabat la setmana, per tant hem de printar la mitjana, el max i el min */
        if (t % 7 == 0)
        {
            printf("Setmana %d: Mitjana: %f, Max: %f, Min %f\n", t / 7, mitjana, max, min);
            if (mitjana > 20.0f)
                mitjana_sup_20++;
        }
        /* Comença la setmana, iniciem mitjanes i altres valors */
        else if (t % 7 == 1)
        {
            max = temp;
            min = temp;
            mitjana = temp;
        }
    }
    printf("El dia amb temperatura màxima ha sigut el dia %d amb %fºC\n"
           "%d setmanes han tingut mitjana superior a 20ºC\n",
           absolute_max, absolute_max_value, mitjana_sup_20);

    return 0;
}