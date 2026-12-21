/* Aquest programa calcula el perímetre i l'àrea d'un triangle
Autor: Oriol Giner Díaz
*/
#include <stdio.h>
#include <math.h>

float longitud(float *x1, float *y1, float *x2, float *y2);
float area_triangle(float *x1, float *y1, float *x2, float *y2, float *x3, float *y3);

int main(void)
{
    float x1, y1, x2, y2, x3, y3, area, perimetre;
    puts("Introdueix els 3 punts del triangle en el seguent format:\n(x, y), (x, y), (x, y)");
    scanf("(%f, %f), (%f, %f), (%f, %f)", &x1, &y1, &x2, &y2, &x3, &y3);
    perimetre = longitud(&x1, &y1, &x2, &y2) + longitud(&x2, &y2, &x3, &y3) + longitud(&x1, &y1, &x3, &y3);
    area = area_triangle(&x1, &y1, &x2, &y2, &x3, &y3);
    

    printf("El perimetre és %f\n", perimetre);
    printf("L'area és %f\n", area);
    return 0;
}

float longitud(float *x1, float *y1, float *x2, float *y2)
{
    return sqrt((*y2 - *y1) * (*y2 - *y1) + (*x2 - *x1) * (*x2 - *x1));
}
float area_triangle(float *x1, float *y1, float *x2, float *y2, float *x3, float *y3)
{
    return 0.5f * fabs(*x1 * (*y2 - *y3) + *x2 * (*y3 - *y1) + *x3 * (*y1 - *y2));
}
