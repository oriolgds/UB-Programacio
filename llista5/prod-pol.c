/* Aquest codi defineix una funció que multiplica polinomis i després calcula el polinomi p a una potència k
 * Autor: Oriol Giner Díaz
 */
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
int prod_pol(int n, int m, double *p, double *q, double *pq);

int main(){
    int n, m; unsigned k, i = 0; double *p, *q, *pq;
    /* Legir grau*/
    printf("Introdueix el grau del polinomi p: ");
    if(scanf(" %d", &n)!=1) return 1;
    printf("Introdueix la potencia k tq p(x)^k: ");
    if(scanf(" %u", &k)!=1 || k<0) return 1;
    p = (double *)malloc(n * sizeof(double));
    if(p == NULL) return 50;
    m = n;
    printf("Introdueix els coeficients separats per espais: ");
    while(scanf(" %lf", &p[i])==1 && i<n){
        i++;
        q[i] = p[i];
    }
    /* Inicialitzar pq a 0 */
    pq = (double *)calloc((n*m+1) * sizeof(double));
    /* Calcular p(x)^k*/
    for(i = 0; i<k; i++){
        prod_pol
    }



    return 0;
}
