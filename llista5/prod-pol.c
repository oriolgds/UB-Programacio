/* Aquest codi defineix una funció que multiplica polinomis i després calcula el polinomi p elevat a una potència k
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
    if(scanf(" %u", &k)!=1 || k<1) return 1;
    p = (double *)malloc((n+1) * sizeof(double));
    q = (double *)malloc((n+1) * sizeof(double));
    if(p == NULL || q == NULL) return 50;
    m = n;
    printf("Introdueix els coeficients separats per espais: ");
    for(i = 0; i<=n; i++){
        if(scanf(" %lf", &p[i])==1){
            q[i] = p[i];
        }
        else {
            return -1;
        }
    }
    /* Calcular p(x)^k*/
    for(i = 1; i<k; i++){
        /* Inicialitzar pq a 0 */
        pq = (double *)calloc((n+m+1), sizeof(double));
        n = prod_pol(n, m, p, q, pq);
        free(p);
        p = pq;
        /*free(pq);*/
    }
    /* Printar el polinomi p */
    printf("%g", p[0]);
    for(i = 1; i<=n; i++){
        if(p[i]<0){
            printf(" - %gx^%d", fabs(p[i]), i);
        }
        else {
            printf(" + %gx^%d", fabs(p[i]), i);
        }

    }
    printf("\n\n");
    free(p);
    free(q);
    /*free(pq);*/
    return 0;
}
int prod_pol(int n, int m, double *p, double *q, double *pq){
    int i, j;
    for(i=0; i <= n; i++){
        for(j = 0; j<=m; j++){
            pq[j+i] += q[j]*p[i];
        }
    }
    return n+m;
}
