/* Aquest codi omple un vector u de manera que els valors quedin ordenats
 * Autor: Oriol Giner Díaz
*/
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

int omplir_vector(int *u, int n);
void printar_vector(int *u, int n);
int main(){
    int n, *u, *v, d, i, c = 0;
    printf("n = ");
    if(scanf(" %d", &n) != 1 || n < 1) exit(1);
    /* Reservar memoria per al vector n components */
    u = (int *) malloc(n * sizeof(*u));
    if(u == NULL) exit(50);
    omplir_vector(u, n);
    /* Mentre s'introdueixin nombres enters */
    printf("vector = "); printar_vector(u, n);
    printf("\n Nou numero -> ");
    while(scanf(" %d", &d) == 1){
        v = realloc(u, ++n * sizeof(u[0]));
        if(v == NULL) exit(50);
        u = v;
        /* Ja em ampliat la mida del vector en 1, ara trobarem el lloc pel valor d tal que el vector v quedi ordenat */
        for(i = n - 2; i >= 0 && c == 0; i--){
            if(d > u[i]){
                u[i + 1] = d;
                c = 1;
            }
            else {
                u[i + 1] = u[i];                
            }
        }
        if(c == 0){
            u[0] = d;
        }
        else {
            c = 0;
        }        
        printf("vector = "); printar_vector(u, n);
        printf("\n Nou numero -> ");
    }
    return 0;
}
int omplir_vector(int *u, int n){
    int i;
    /*n/=2;*/
    srand(time(NULL));
    u[0] = rand() % 10 - 5;
    for(i = 1; i < n; i++){
        u[i] = u[i - 1] + rand() % 10 + 1;
    }
    return 0;
}
void printar_vector(int *u, int n){
    int i;
    printf("[");
    for(i = 0; i < n - 1; i++){
        printf("%d, ", *(u + i));        
    }
    printf("%d]", u[i]);
}